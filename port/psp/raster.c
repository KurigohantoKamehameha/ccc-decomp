// Fills pixels the way the PSP's graphics chip does, with the same textures, tests and blending, into the game's own video memory.
#include "../platform/platform.h"
#include "ge.h"
#include "kernel.h"
#include "symbols.h"
#include "texture.h"

#include <math.h>
#include <string.h>

#define MAX_WORKERS 6
#define WORKER_STACK 0x20000
#define MAX_SHAPES 16384
#define MAX_BATCHES 512
#define MAX_PALETTES 256
#define BAND_ROWS 8
// Waking the other threads costs as much as drawing about this many pixels.
#define FEW_PIXELS 3000
#define VRAM_BASE 0x04000000u

enum {
    FUNCTION_NEVER,
    FUNCTION_ALWAYS,
    FUNCTION_EQUAL,
    FUNCTION_NOT_EQUAL,
    FUNCTION_LESS,
    FUNCTION_LESS_EQUAL,
    FUNCTION_GREATER,
    FUNCTION_GREATER_EQUAL
};

typedef enum ShapeKind {
    SHAPE_POINT,
    SHAPE_LINE,
    SHAPE_SPRITE,
    SHAPE_TRIANGLE
} ShapeKind;

typedef struct Shape {
    ShapeKind kind;
    GeVertex corners[3];
} Shape;

// What the registers say, taken apart once per draw command.
typedef struct Setup {
    uint8_t *frame;
    uint16_t *depth;
    int frameStride;
    int depthStride;
    int format;
    int left, top, right, bottom;
    int minDepth, maxDepth;
    int isClear, clearsColor, clearsAlpha, clearsDepth;
    int hasTexture;
    Fetch fetch;
    Level levels[MAX_LEVELS];
    int levelCount;
    int isLinear, isLinearFar;
    int clampU, clampV;
    int function, usesAlpha, isDoubled;
    int environment[3];
    int hasFog;
    int fogColor[3];
    int alphaTest, alphaValue, alphaMask;
    int colorTest;
    uint32_t colorValue, colorMask;
    int hasStencil, stencilTest, stencilValue, stencilMask;
    int stencilActions[3];
    int depthTest, writesDepth;
    int hasBlend, sourceFactor, targetFactor, equation;
    int hasSimpleBlend;
    int canHideEarly;
    int fixedSource[3], fixedTarget[3];
    int hasDither;
    int hasLogic;
    uint32_t keep;
    int isSmooth;
    int logic;
    uint32_t dither[4];
    int levelMode;
    float levelBias;
    int hasSpecular;
    int hidesFace, shownFace;
    // Whether its pixels can be drawn in groups, and which results of a comparison pass: less, equal, greater
    int isCommon;
    int depthPasses, alphaPasses;
} Setup;

// The shapes of one draw command.
typedef struct Batch {
    Setup setup;
    int firstShape;
    int shapeCount;
} Batch;

static Setup s_Next;
static Batch s_Batches[MAX_BATCHES];
static int s_BatchCount;
// How far down the waiting shapes may reach.
static int s_RowCount;

static Shape s_Shapes[MAX_SHAPES];
static int s_ShapeCount;
static float s_PixelEstimate;
static int s_WorkerCount;
static int s_ActiveWorkers;
// A picture drawn onto itself has to go on pixel by pixel.
static int s_IsReadingFrame;
static PlatformSignal *s_Start[MAX_WORKERS];
static PlatformSignal *s_Done;
static uint32_t s_Palettes[MAX_PALETTES][256];
static int s_Palette;

static void Flush(void);

static int Max(int a, int b)
{
    return a > b ? a : b;
}

static int Min(int a, int b)
{
    return a < b ? a : b;
}

static uint32_t Pack(uint32_t c, int format)
{
    switch (format) {
    case GE_FORMAT_5650:
        return (c >> 3 & 31) | (c >> 10 & 63) << 5 | (c >> 19 & 31) << 11;
    case GE_FORMAT_5551:
        return (c >> 3 & 31) | (c >> 11 & 31) << 5 | (c >> 19 & 31) << 10 | (c >> 31) << 15;
    case GE_FORMAT_4444:
        return (c >> 4 & 15) | (c >> 12 & 15) << 4 | (c >> 20 & 15) << 8 | (c >> 28) << 12;
    default:
        return c;
    }
}

// The library's floorf is a slow call on processors that cannot be assumed to have an instruction for it.
static inline int Floor(float value)
{
    // Without a sign, because a triangle far outside the picture can have the lowest number there is.
    const uint32_t whole = (uint32_t)(int)value;
    return (int)(whole - (value < (float)(int)whole));
}

static uint32_t Sample(const Setup *s, float u, float v, int level, int isLinear)
{
    const Level *t = &s->levels[level];
    int x, y, nextX, nextY, shareX, shareY;
    if (level) {
        float share = 1.0f / (1 << level);
        u *= share;
        v *= share;
    }
    if (!isLinear)
        return s->fetch(t, Texture_Wrap(Floor(u), t->width, s->clampU), Texture_Wrap(Floor(v), t->height, s->clampV));
    x = (int)((uint32_t)Floor(u * 16) - 8);
    y = (int)((uint32_t)Floor(v * 16) - 8);
    shareX = x & 15;
    shareY = y & 15;
    nextX = Texture_Wrap((x >> 4) + 1, t->width, s->clampU);
    nextY = Texture_Wrap((y >> 4) + 1, t->height, s->clampV);
    x = Texture_Wrap(x >> 4, t->width, s->clampU);
    y = Texture_Wrap(y >> 4, t->height, s->clampV);
    return Texture_Mix(Texture_Mix(s->fetch(t, x, y), s->fetch(t, nextX, y), shareX), Texture_Mix(s->fetch(t, x, nextY), s->fetch(t, nextX, nextY), shareX), shareY);
}

static void SetUpTexture(void)
{
    if (Texture_UsesPalette() && Texture_IsPaletteNew()) {
        if (s_Palette == MAX_PALETTES - 1)
            Flush();
        s_Palette++;
        Texture_ReadPalette(s_Palettes[s_Palette]);
    }
    s_Next.levelCount = Texture_Read(s_Next.levels, s_Palettes[s_Palette], &s_Next.fetch);
    if (!s_Next.levelCount)
        s_Next.hasTexture = 0;
    else if (s_Next.levelCount == 1)
        Symbols_Replace(&s_Next.levels[0], &s_Next.fetch, Flush);
    s_Next.isLinear = Ge_Bits(GE_TEXTURE_FILTER, 8, 1);
    s_Next.isLinearFar = Ge_Bits(GE_TEXTURE_FILTER, 0, 1);
    s_Next.clampU = Ge_Bits(GE_TEXTURE_WRAP, 0, 1);
    s_Next.clampV = Ge_Bits(GE_TEXTURE_WRAP, 8, 1);
    s_Next.function = Ge_Bits(GE_TEXTURE_FUNCTION, 0, 3);
    s_Next.usesAlpha = Ge_Bits(GE_TEXTURE_FUNCTION, 8, 1);
    s_Next.isDoubled = Ge_Bits(GE_TEXTURE_FUNCTION, 16, 1);
}

static void Split(int reg, int out[3])
{
    out[0] = Ge_Bits(reg, 0, 8);
    out[1] = Ge_Bits(reg, 8, 8);
    out[2] = Ge_Bits(reg, 16, 8);
}

// Some effects draw a picture onto itself. Then the order of the rows matters.
static int ReadsFrame(void)
{
    const int rows = Max(s_RowCount, s_Next.bottom + 1);
    const uint8_t *end = s_Next.frame + rows * s_Next.frameStride * (s_Next.format == GE_FORMAT_8888 ? 4 : 2);
    const uint8_t *depthEnd = (const uint8_t *)(s_Next.depth + rows * s_Next.depthStride);
    int i;
    for (i = 0; s_Next.hasTexture && i < s_Next.levelCount; i++) {
        const uint8_t *from = s_Next.levels[i].pixels;
        const uint8_t *to = from + s_Next.levels[i].stride * s_Next.levels[i].height;
        if ((from < end && to > s_Next.frame) || (from < depthEnd && to > (const uint8_t *)s_Next.depth))
            return 1;
    }
    return 0;
}

// Whether a blend factor is the same for red, green and blue.
static int IsSameForAll(int factor)
{
    return factor >= 2 && factor < 10;
}

// Bits for a value below, equal to and above the reference
static int GetPasses(int function)
{
    static const uint8_t passes[8] = {0, 7, 2, 5, 1, 3, 4, 6};
    return passes[function];
}

static int IsCommon(void)
{
    const Setup *s = &s_Next;
    if (s->isClear || s->hasStencil || s->hasLogic || s->hasSpecular || s->colorTest != FUNCTION_ALWAYS || (s->hasTexture && s->function))
        return 0;
    return !s->hasBlend || (IsSameForAll(s->sourceFactor) && s->targetFactor >= 2 && (s->equation < 3 || s->equation > 5));
}

static void Begin(void)
{
    s_Next.frame = Ge_GetPointer(VRAM_BASE | (g_Ge.regs[GE_FRAME_ADDRESS] & 0x1FFFF0));
    s_Next.depth = Ge_GetPointer(VRAM_BASE | (g_Ge.regs[GE_DEPTH_ADDRESS] & 0x1FFFF0));
    s_Next.frameStride = Ge_Bits(GE_FRAME_STRIDE, 0, 11);
    s_Next.depthStride = Ge_Bits(GE_DEPTH_STRIDE, 0, 11);
    s_Next.format = Ge_Bits(GE_FRAME_FORMAT, 0, 2);
    s_Next.left = Ge_Bits(GE_SCISSOR_START, 0, 10);
    s_Next.top = Ge_Bits(GE_SCISSOR_START, 10, 10);
    s_Next.right = Ge_Bits(GE_SCISSOR_END, 0, 10);
    s_Next.bottom = Ge_Bits(GE_SCISSOR_END, 10, 10);
    // Shapes given in screen coordinates have no depth limits.
    s_Next.minDepth = Ge_Bits(GE_VERTEX_TYPE, 23, 1) ? 0 : Ge_Bits(GE_MIN_DEPTH, 0, 16);
    s_Next.maxDepth = Ge_Bits(GE_VERTEX_TYPE, 23, 1) ? 0xFFFF : Ge_Bits(GE_MAX_DEPTH, 0, 16);
    s_Next.isClear = Ge_Bits(GE_CLEAR_MODE, 0, 1);
    s_Next.clearsColor = Ge_Bits(GE_CLEAR_MODE, 8, 1);
    s_Next.clearsAlpha = Ge_Bits(GE_CLEAR_MODE, 9, 1);
    s_Next.clearsDepth = Ge_Bits(GE_CLEAR_MODE, 10, 1);
    s_Next.isSmooth = Ge_Bits(GE_SMOOTH, 0, 1);
    s_Next.keep = (g_Ge.regs[GE_MASK_COLOR] & 0xFFFFFF) | g_Ge.regs[GE_MASK_ALPHA] << 24;
    s_Next.hasTexture = !s_Next.isClear && Ge_Bits(GE_TEXTURE_ON, 0, 1);
    if (s_Next.hasTexture)
        SetUpTexture();
    Split(GE_TEXTURE_COLOR, s_Next.environment);
    s_Next.hasFog = Ge_Bits(GE_FOG_ON, 0, 1) && !Ge_Bits(GE_VERTEX_TYPE, 23, 1);
    Split(GE_FOG_COLOR, s_Next.fogColor);
    s_Next.alphaTest = Ge_Bits(GE_ALPHA_TEST_ON, 0, 1) ? Ge_Bits(GE_ALPHA_TEST, 0, 3) : FUNCTION_ALWAYS;
    s_Next.alphaMask = Ge_Bits(GE_ALPHA_TEST, 16, 8);
    s_Next.alphaValue = Ge_Bits(GE_ALPHA_TEST, 8, 8) & s_Next.alphaMask;
    s_Next.colorTest = Ge_Bits(GE_COLOR_TEST_ON, 0, 1) ? Ge_Bits(GE_COLOR_TEST, 0, 2) : FUNCTION_ALWAYS;
    s_Next.colorMask = Ge_Bits(GE_COLOR_TEST_MASK, 0, 24);
    s_Next.colorValue = Ge_Bits(GE_COLOR_TEST_VALUE, 0, 24) & s_Next.colorMask;
    s_Next.hasStencil = Ge_Bits(GE_STENCIL_TEST_ON, 0, 1);
    s_Next.stencilTest = Ge_Bits(GE_STENCIL_TEST, 0, 3);
    s_Next.stencilValue = Ge_Bits(GE_STENCIL_TEST, 8, 8);
    s_Next.stencilMask = Ge_Bits(GE_STENCIL_TEST, 16, 8);
    s_Next.stencilActions[0] = Ge_Bits(GE_STENCIL_ACTION, 0, 3);
    s_Next.stencilActions[1] = Ge_Bits(GE_STENCIL_ACTION, 8, 3);
    s_Next.stencilActions[2] = Ge_Bits(GE_STENCIL_ACTION, 16, 3);
    s_Next.depthTest = Ge_Bits(GE_DEPTH_TEST_ON, 0, 1) ? Ge_Bits(GE_DEPTH_TEST, 0, 3) : FUNCTION_ALWAYS;
    s_Next.writesDepth = Ge_Bits(GE_DEPTH_TEST_ON, 0, 1) && !Ge_Bits(GE_DEPTH_WRITE_OFF, 0, 1);
    s_Next.hasBlend = Ge_Bits(GE_BLEND_ON, 0, 1);
    s_Next.sourceFactor = Ge_Bits(GE_BLEND, 0, 4);
    s_Next.targetFactor = Ge_Bits(GE_BLEND, 4, 4);
    s_Next.equation = Ge_Bits(GE_BLEND, 8, 3);
    s_Next.hasSimpleBlend = (s_Next.equation == 0 || s_Next.equation > 5) && IsSameForAll(s_Next.sourceFactor) && s_Next.targetFactor >= 2;
    // Hidden pixels change nothing without a stencil.
    s_Next.canHideEarly = !s_Next.isClear && !s_Next.hasStencil && s_Next.depthTest != FUNCTION_ALWAYS;
    Split(GE_BLEND_FIXED_SOURCE, s_Next.fixedSource);
    Split(GE_BLEND_FIXED_TARGET, s_Next.fixedTarget);
    s_Next.hasDither = Ge_Bits(GE_DITHER_ON, 0, 1) && s_Next.format != GE_FORMAT_8888;
    s_Next.hasLogic = Ge_Bits(GE_LOGIC_ON, 0, 1);
    s_Next.logic = Ge_Bits(GE_LOGIC, 0, 4);
    memcpy(s_Next.dither, &g_Ge.regs[GE_DITHER], sizeof(s_Next.dither));
    s_Next.levelMode = Ge_Bits(GE_TEXTURE_LEVEL, 0, 2);
    s_Next.levelBias = (int8_t)Ge_Bits(GE_TEXTURE_LEVEL, 16, 8) / 16.0f;
    s_Next.hasSpecular = Ge_Bits(GE_SEPARATE_SPECULAR, 0, 1) && Ge_Bits(GE_LIGHTING_ON, 0, 1);
    s_Next.hidesFace = !s_Next.isClear && Ge_Bits(GE_CULL_ON, 0, 1);
    s_Next.shownFace = Ge_Bits(GE_CULL_FACE, 0, 1);
    s_Next.depthPasses = GetPasses(s_Next.depthTest);
    s_Next.alphaPasses = GetPasses(s_Next.alphaTest);
    s_Next.isCommon = IsCommon();
    // What waits must be drawn first when the picture goes elsewhere or is read as a texture.
    if (s_BatchCount && (s_Next.frame != s_Batches[0].setup.frame || s_Next.depth != s_Batches[0].setup.depth ||
                            s_Next.frameStride != s_Batches[0].setup.frameStride || s_Next.format != s_Batches[0].setup.format || ReadsFrame()))
        Flush();
}

// Pixels

static int Compare(int function, int value, int reference)
{
    switch (function) {
    case FUNCTION_NEVER:
        return 0;
    case FUNCTION_EQUAL:
        return value == reference;
    case FUNCTION_NOT_EQUAL:
        return value != reference;
    case FUNCTION_LESS:
        return value < reference;
    case FUNCTION_LESS_EQUAL:
        return value <= reference;
    case FUNCTION_GREATER:
        return value > reference;
    case FUNCTION_GREATER_EQUAL:
        return value >= reference;
    default:
        return 1;
    }
}

static inline int Clamp(int value)
{
    return value < 0 ? 0 : value > 255 ? 255 : value;
}

static uint32_t ReadFrame(const Setup *s, int x, int y)
{
    int at = y * s->frameStride + x;
    if (s->format == GE_FORMAT_8888)
        return ((const uint32_t *)s->frame)[at];
    return Ge_Unpack(((const uint16_t *)s->frame)[at], s->format);
}

static void WriteFrame(const Setup *s, int x, int y, uint32_t color, uint32_t keep)
{
    int at = y * s->frameStride + x;
    if (s->format == GE_FORMAT_8888) {
        uint32_t *to = (uint32_t *)s->frame + at;
        *to = (color & ~keep) | (*to & keep);
    } else {
        uint16_t *to = (uint16_t *)s->frame + at;
        uint32_t packed = Pack(keep, s->format);
        *to = (Pack(color, s->format) & ~packed) | (*to & packed);
    }
}

static int ActOnStencil(const Setup *s, int action, int stencil)
{
    switch (action) {
    case 1:
        return 0;
    case 2:
        return s->stencilValue;
    case 3:
        return ~stencil & 0xFF;
    // One step of the few bits a 16-bit frame keeps.
    case 4:
        if (s->format == GE_FORMAT_4444)
            return stencil >= 0xF0 ? stencil : stencil + 0x11;
        return s->format == GE_FORMAT_5551 ? 255 : Clamp(stencil + 1);
    case 5:
        if (s->format == GE_FORMAT_4444)
            return stencil < 0x11 ? stencil : stencil - 0x11;
        return s->format == GE_FORMAT_5551 ? 0 : Clamp(stencil - 1);
    default:
        return stencil;
    }
}

static int GetFactor(int factor, int other, int sourceAlpha, int targetAlpha, int fixed)
{
    switch (factor) {
    case 0:
        return other;
    case 1:
        return 255 - other;
    case 2:
        return sourceAlpha;
    case 3:
        return 255 - sourceAlpha;
    case 4:
        return targetAlpha;
    case 5:
        return 255 - targetAlpha;
    case 6:
        return Clamp(sourceAlpha * 2);
    case 7:
        return 255 - Clamp(sourceAlpha * 2);
    case 8:
        return Clamp(targetAlpha * 2);
    case 9:
        return 255 - Clamp(targetAlpha * 2);
    default:
        return fixed;
    }
}

static inline void BlendPixel(const Setup *s, int color[4], uint32_t old)
{
    int alpha = color[3];
    int from = s->sourceFactor == 2 ? alpha : GetFactor(s->sourceFactor, 0, alpha, old >> 24, 0);
    int to = s->targetFactor == 3 ? 255 - alpha : GetFactor(s->targetFactor, 0, alpha, old >> 24, 0);
    int hasFixedTarget = s->targetFactor >= 10;
    int i;
    for (i = 0; i < 3; i++) {
        int target = old >> i * 8 & 0xFF;
        int share = hasFixedTarget ? s->fixedTarget[i] : to;
        color[i] = Clamp(((color[i] * 2 + 1) * (from * 2 + 1) + (target * 2 + 1) * (share * 2 + 1)) >> 10);
    }
}

static int Blend(const Setup *s, int source, int target, int sourceAlpha, int targetAlpha, int i)
{
    int a, b;
    switch (s->equation) {
    case 3:
        return source < target ? source : target;
    case 4:
        return source > target ? source : target;
    case 5:
        return source > target ? source - target : target - source;
    }
    a = (source * 2 + 1) * (GetFactor(s->sourceFactor, target, sourceAlpha, targetAlpha, s->fixedSource[i]) * 2 + 1);
    b = (target * 2 + 1) * (GetFactor(s->targetFactor, source, sourceAlpha, targetAlpha, s->fixedTarget[i]) * 2 + 1);
    if (s->equation == 1)
        return Clamp((a - b) >> 10);
    if (s->equation == 2)
        return Clamp((b - a) >> 10);
    return Clamp((a + b) >> 10);
}

static uint32_t Combine(const Setup *s, uint32_t a, uint32_t b)
{
    switch (s->logic) {
    case 0:
        return 0;
    case 1:
        return a & b;
    case 2:
        return a & ~b;
    case 3:
        return a;
    case 4:
        return ~a & b;
    case 5:
        return b;
    case 6:
        return a ^ b;
    case 7:
        return a | b;
    case 8:
        return ~(a | b);
    case 9:
        return ~(a ^ b);
    case 10:
        return ~b;
    case 11:
        return a | ~b;
    case 12:
        return ~a;
    case 13:
        return ~a | b;
    case 14:
        return ~(a & b);
    default:
        return ~0u;
    }
}

static inline void ApplyTexture(const Setup *s, int color[4], uint32_t texel)
{
    int texture[4] = {(int)(texel & 0xFF), (int)(texel >> 8 & 0xFF), (int)(texel >> 16 & 0xFF), (int)(texel >> 24)};
    int i;
    for (i = 0; i < 3; i++) {
        switch (s->function) {
        case 0:
            color[i] = (color[i] + 1) * texture[i] >> 8;
            break;
        case 1:
            color[i] = s->usesAlpha ? (color[i] * (255 - texture[3]) + texture[i] * texture[3]) / 255 : texture[i];
            break;
        case 2:
            color[i] = (color[i] * (255 - texture[i]) + s->environment[i] * texture[i]) / 255;
            break;
        case 3:
            color[i] = texture[i];
            break;
        default:
            color[i] = Clamp(color[i] + texture[i]);
            break;
        }
        if (s->isDoubled)
            color[i] = Clamp(color[i] * 2);
    }
    if (s->usesAlpha) {
        if (s->function == 3)
            color[3] = texture[3];
        else if (s->function != 1)
            color[3] = (color[3] + 1) * texture[3] >> 8;
    }
}

static void ClearPixel(const Setup *s, int x, int y, int z, const int color[4])
{
    uint32_t keep = (s->clearsColor ? 0 : 0xFFFFFF) | (s->clearsAlpha ? 0 : 0xFF000000);
    WriteFrame(s, x, y, color[0] | color[1] << 8 | color[2] << 16 | (uint32_t)color[3] << 24, keep);
    if (s->clearsDepth)
        s->depth[y * s->depthStride + x] = z;
}

static inline void DrawPixel(const Setup *s, int x, int y, int z, int color[4], const int specular[3], int fog)
{
    uint16_t *depth = &s->depth[y * s->depthStride + x];
    uint32_t old;
    uint32_t result;
    int stencil;
    int i;
    if (z < s->minDepth || z > s->maxDepth)
        return;
    for (i = 0; i < 3; i++) {
        if (specular)
            color[i] = Clamp(color[i] + specular[i]);
        if (s->hasFog)
            color[i] = (color[i] * fog + s->fogColor[i] * (255 - fog)) / 255;
    }
    if (s->alphaTest != FUNCTION_ALWAYS && !Compare(s->alphaTest, color[3] & s->alphaMask, s->alphaValue))
        return;
    if (s->colorTest != FUNCTION_ALWAYS
        && !Compare(s->colorTest, (color[0] | color[1] << 8 | color[2] << 16) & s->colorMask, s->colorValue))
        return;
    old = ReadFrame(s, x, y);
    stencil = old >> 24;
    if (s->hasStencil) {
        if (!Compare(s->stencilTest, s->stencilValue & s->stencilMask, stencil & s->stencilMask)) {
            stencil = ActOnStencil(s, s->stencilActions[0], stencil);
            WriteFrame(s, x, y, (uint32_t)stencil << 24, s->keep | 0xFFFFFF);
            return;
        }
        if (!Compare(s->depthTest, z, *depth)) {
            stencil = ActOnStencil(s, s->stencilActions[1], stencil);
            WriteFrame(s, x, y, (uint32_t)stencil << 24, s->keep | 0xFFFFFF);
            return;
        }
    }
    if (s->writesDepth)
        *depth = z;
    if (s->hasBlend && s->hasSimpleBlend) {
        BlendPixel(s, color, old);
    } else if (s->hasBlend) {
        int source[3] = {color[0], color[1], color[2]};
        for (i = 0; i < 3; i++)
            color[i] = Blend(s, source[i], old >> i * 8 & 0xFF, color[3], old >> 24, i);
    }
    if (s->hasDither) {
        int step = s->dither[y & 3] >> (x & 3) * 4 & 15;
        step = step >= 8 ? step - 16 : step;
        for (i = 0; i < 3; i++)
            color[i] = Clamp(color[i] + step);
    }
    // The chip has no alpha of its own in the frame: that byte is the stencil.
    if (s->hasStencil)
        stencil = ActOnStencil(s, s->stencilActions[2], stencil);
    result = color[0] | color[1] << 8 | color[2] << 16;
    if (s->hasLogic)
        result = Combine(s, result, old) & 0xFFFFFF;
    WriteFrame(s, x, y, result | (uint32_t)stencil << 24, s->keep);
}

// Shapes. Every value runs over the screen as a plane.
enum {
    PLANE_Z,
    PLANE_U,
    PLANE_V,
    PLANE_Q,
    PLANE_FOG,
    PLANE_COLOR,
    PLANE_SPECULAR = PLANE_COLOR + 4,
    PLANE_COUNT = PLANE_SPECULAR + 3
};

static void Gather(const GeVertex *in, float out[PLANE_COUNT])
{
    int i;
    out[PLANE_Z] = in->z;
    out[PLANE_U] = in->u;
    out[PLANE_V] = in->v;
    out[PLANE_Q] = in->q;
    out[PLANE_FOG] = in->fog * 255;
    for (i = 0; i < 4; i++)
        out[PLANE_COLOR + i] = in->color[i];
    for (i = 0; i < 3; i++)
        out[PLANE_SPECULAR + i] = in->specular[i];
}

// Picks the smaller picture that fits how many texels a pixel covers.
static int PickLevel(const Setup *s, const float *value, const float *stepX, const float *stepY, int *isLinear)
{
    int mode = s->levelMode;
    float bias = s->levelBias;
    float lod;
    int level;
    if (mode == 1) {
        lod = bias;
    } else {
        float q = value[PLANE_Q];
        float square = q * q;
        float ux = (stepX[PLANE_U] * q - value[PLANE_U] * stepX[PLANE_Q]) / square;
        float vx = (stepX[PLANE_V] * q - value[PLANE_V] * stepX[PLANE_Q]) / square;
        float uy = (stepY[PLANE_U] * q - value[PLANE_U] * stepY[PLANE_Q]) / square;
        float vy = (stepY[PLANE_V] * q - value[PLANE_V] * stepY[PLANE_Q]) / square;
        float most = fmaxf(ux * ux + vx * vx, uy * uy + vy * vy);
        lod = (most > 0 ? log2f(most) / 2 : 0) + bias;
    }
    if (!(lod > 0)) {
        *isLinear = s->isLinear;
        return 0;
    }
    *isLinear = s->isLinearFar;
    level = (int)(lod + 0.5f);
    return level < s->levelCount ? level : s->levelCount - 1;
}

// Eight pixels at a time. Compilers for every processor know these types: four numbers, or two pixels of four 16-bit parts.
typedef float Floats __attribute__((vector_size(16)));
typedef int32_t Ints __attribute__((vector_size(16)));
typedef uint32_t Words __attribute__((vector_size(16)));
typedef uint16_t Parts __attribute__((vector_size(16)));
typedef int16_t SignedParts __attribute__((vector_size(16)));
typedef uint8_t Bytes __attribute__((vector_size(16)));

#define PAIRS (GROUP / 2)
#define ALL_PARTS(VALUE) ((Parts){VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE, VALUE})

static const Parts s_AlphaOnly = {0, 0, 0, 0xFFFF, 0, 0, 0, 0xFFFF};

typedef struct Group {
    int count;
    uint16_t x[GROUP], z[GROUP];
    Ints color[GROUP];
    int fog[GROUP];
    Places places;
} Group;

static inline Parts Widen(Words pixels, int isSecond)
{
    const Bytes none = {0};
#if __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
    if (isSecond)
        return (Parts)__builtin_shufflevector((Bytes)pixels, none, 16, 11, 16, 10, 16, 9, 16, 8, 16, 15, 16, 14, 16, 13, 16, 12);
    return (Parts)__builtin_shufflevector((Bytes)pixels, none, 16, 3, 16, 2, 16, 1, 16, 0, 16, 7, 16, 6, 16, 5, 16, 4);
#else
    if (isSecond)
        return (Parts)__builtin_shufflevector((Bytes)pixels, none, 8, 24, 9, 25, 10, 26, 11, 27, 12, 28, 13, 29, 14, 30, 15, 31);
    return (Parts)__builtin_shufflevector((Bytes)pixels, none, 0, 16, 1, 17, 2, 18, 3, 19, 4, 20, 5, 21, 6, 22, 7, 23);
#endif
}

static inline Words Narrow(Parts first, Parts second)
{
#if __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
    return (Words)__builtin_shufflevector((Bytes)first, (Bytes)second, 7, 5, 3, 1, 15, 13, 11, 9, 23, 21, 19, 17, 31, 29, 27, 25);
#else
    return (Words)__builtin_shufflevector((Bytes)first, (Bytes)second, 0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30);
#endif
}

static inline Parts Choose(Parts mask, Parts yes, Parts no)
{
    return (yes & mask) | (no & ~mask);
}

// To 0 to 255, from numbers that fit 16 bits with a sign
static inline Parts LimitParts(SignedParts value)
{
    const SignedParts most = (SignedParts)ALL_PARTS(255);
    value &= ~(value < 0);
    return Choose((Parts)(value > most), (Parts)most, (Parts)value);
}

static inline Parts SpreadAlpha(Parts color)
{
    return __builtin_shufflevector(color, color, 3, 3, 3, 3, 7, 7, 7, 7);
}

static inline Parts RepeatPart(int first, int second)
{
    return (Parts){first, first, first, first, second, second, second, second};
}

static inline Parts RepeatColor(const int color[3])
{
    return (Parts){color[0], color[1], color[2], 0, color[0], color[1], color[2], 0};
}

static inline Words UnpackFour(Words p, int format)
{
    switch (format) {
    case GE_FORMAT_5650:
        return (p << 3 & 0xF8) | (p >> 2 & 7) | (p << 5 & 0xFC00) | (p >> 1 & 0x300) | (p << 8 & 0xF80000) | (p << 3 & 0x70000) | 0xFF000000;
    case GE_FORMAT_5551:
        return (p << 3 & 0xF8) | (p >> 2 & 7) | (p << 6 & 0xF800) | (p << 1 & 0x700) | (p << 9 & 0xF80000) | (p << 4 & 0x70000) |
            ((Words)((p & 0x8000) != 0) & 0xFF000000);
    case GE_FORMAT_4444:
        p = (p & 15) | (p << 4 & 0xF00) | (p << 8 & 0xF0000) | (p << 12 & 0xF000000);
        return p | p << 4;
    default:
        return p;
    }
}

static inline Words PackFour(Words c, int format)
{
    switch (format) {
    case GE_FORMAT_5650:
        return (c >> 3 & 31) | (c >> 5 & 0x7E0) | (c >> 8 & 0xF800);
    case GE_FORMAT_5551:
        return (c >> 3 & 31) | (c >> 6 & 0x3E0) | (c >> 9 & 0x7C00) | (c >> 16 & 0x8000);
    case GE_FORMAT_4444:
        return (c >> 4 & 15) | (c >> 8 & 0xF0) | (c >> 12 & 0xF00) | (c >> 16 & 0xF000);
    default:
        return c;
    }
}

static inline Words LoadWords(const uint32_t *from)
{
    Words words;
    memcpy(&words, from, sizeof(words));
    return words;
}

static inline Parts MixParts(Parts a, Parts b, Parts share)
{
    return (a * (16 - share) + b * share) >> 4;
}

static void TextureGroup(const Setup *s, const Group *g, const Level *level, int isLinear, Sampler sampler, Parts color[PAIRS])
{
    const Parts kept = s->usesAlpha ? (Parts){0} : s_AlphaOnly;
    uint32_t texels[4][GROUP];
    int i;
    sampler(level, &g->places, g->count, texels);
    for (i = 0; i * 2 < g->count; i++) {
        const int at = i / 2 * 4;
        Parts texel = Widen(LoadWords(&texels[0][at]), i & 1);
        Parts mixed;
        if (isLinear) {
            const int *u = &g->places.u[i * 2], *v = &g->places.v[i * 2];
            const Parts shareU = RepeatPart(u[0] & 15, u[1] & 15);
            const Parts top = MixParts(texel, Widen(LoadWords(&texels[1][at]), i & 1), shareU);
            const Parts bottom = MixParts(Widen(LoadWords(&texels[2][at]), i & 1), Widen(LoadWords(&texels[3][at]), i & 1), shareU);
            texel = MixParts(top, bottom, RepeatPart(v[0] & 15, v[1] & 15));
        }
        mixed = (color[i] + 1) * texel >> 8;
        if (s->isDoubled)
            mixed = Choose(s_AlphaOnly, mixed, LimitParts((SignedParts)(mixed * 2)));
        color[i] = Choose(kept, color[i], mixed);
    }
}

static inline Parts GetFactors(int factor, Parts source, Parts target)
{
    Parts alpha = SpreadAlpha(factor == 2 || factor == 3 || factor == 6 || factor == 7 ? source : target);
    if (factor >= 6)
        alpha = LimitParts((SignedParts)(alpha * 2));
    return factor & 1 ? 255 - alpha : alpha;
}

// The chip calculates (color * 2 + 1) * (from * 2 + 1) for both sides, adds them and divides by 1024. This gives the same in 16 bits.
static inline Parts BlendPair(const Setup *s, Parts color, Parts old, Parts fixed)
{
    const Parts from = GetFactors(s->sourceFactor, color, old);
    const Parts to = s->targetFactor >= 10 ? fixed : GetFactors(s->targetFactor, color, old);
    Parts a = color * from, b = old * to;
    Parts sumA = color + from, sumB = old + to;
    if (s->equation == 1 || s->equation == 2) {
        const Parts flip = ALL_PARTS(s->equation == 2 ? 0xFFFF : 0);
        const SignedParts whole = (SignedParts)((a >> 8) - (b >> 8));
        const SignedParts rest = (SignedParts)(((a & 255) - (b & 255)) * 2 + sumA - sumB);
        // Turned around by its sign: -x is ~x + 1.
        const SignedParts turned = (SignedParts)(((Parts)rest ^ flip) - flip);
        return LimitParts((SignedParts)(((Parts)whole ^ flip) - flip) + (turned >> 9));
    }
    return LimitParts((SignedParts)((a >> 8) + (b >> 8) + ((((a & 255) + (b & 255)) * 2 + sumA + sumB + 1) >> 9)));
}

static void ReadGroup(const Setup *s, const Group *g, int y, uint32_t out[GROUP])
{
    int i;
    if (s->format == GE_FORMAT_8888) {
        const uint32_t *frame = (const uint32_t *)s->frame + y * s->frameStride;
        for (i = 0; i < g->count; i++)
            out[i] = frame[g->x[i]];
    } else {
        const uint16_t *frame = (const uint16_t *)s->frame + y * s->frameStride;
        for (i = 0; i < g->count; i++)
            out[i] = frame[g->x[i]];
    }
}

static void WriteGroup(const Setup *s, const Group *g, int y, const uint32_t pixels[GROUP], int shown)
{
    const uint32_t keep = Pack(s->keep | 0xFF000000, s->format);
    uint16_t *depth = &s->depth[y * s->depthStride];
    int i;
    for (i = 0; i < g->count; i++) {
        const int at = g->x[i];
        if (!(shown >> i & 1))
            continue;
        if (s->format == GE_FORMAT_8888) {
            uint32_t *to = (uint32_t *)s->frame + y * s->frameStride + at;
            *to = (pixels[i] & ~keep) | (*to & keep);
        } else {
            uint16_t *to = (uint16_t *)s->frame + y * s->frameStride + at;
            *to = (pixels[i] & ~keep) | (*to & keep);
        }
        if (s->writesDepth)
            depth[at] = g->z[i];
    }
}

// Which pixels pass, one bit for each
static int TestAlpha(const Setup *s, const Parts color[PAIRS], int count)
{
    const int passes = s->alphaPasses, value = s->alphaValue, mask = s->alphaMask;
    int shown = 0;
    int i;
    for (i = 0; i < count; i++) {
        const int alpha = (i & 1 ? color[i / 2][7] : color[i / 2][3]) & mask;
        shown |= (passes >> ((alpha > value) - (alpha < value) + 1) & 1) << i;
    }
    return shown;
}

static void DrawGroup(const Setup *s, const Group *g, int y, const Level *level, int isLinear, Sampler sampler)
{
    const Parts fogColor = RepeatColor(s->fogColor), fixed = RepeatColor(s->fixedTarget);
    const uint32_t dither = s->dither[y & 3];
    int shown = (1 << g->count) - 1;
    uint32_t pixels[GROUP] = {0};
    Parts color[PAIRS];
    int i;
    for (i = 0; i < PAIRS; i++) {
        const Ints a = g->color[i * 2], b = g->color[i * 2 + 1];
#if __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
        color[i] = __builtin_shufflevector((Parts)a, (Parts)b, 1, 3, 5, 7, 9, 11, 13, 15);
#else
        color[i] = __builtin_shufflevector((Parts)a, (Parts)b, 0, 2, 4, 6, 8, 10, 12, 14);
#endif
    }
    if (sampler)
        TextureGroup(s, g, level, isLinear, sampler, color);
    if (s->alphaTest != FUNCTION_ALWAYS) {
        shown = TestAlpha(s, color, g->count);
        if (!shown)
            return;
    }
    if (s->hasBlend)
        ReadGroup(s, g, y, pixels);
    for (i = 0; i * 2 < g->count; i++) {
        if (s->hasFog) {
            const Parts fog = RepeatPart(g->fog[i * 2], g->fog[i * 2 + 1]);
            const Parts sum = color[i] * fog + fogColor * (255 - fog);
            // The same as a division by 255
            color[i] = Choose(s_AlphaOnly, color[i], (sum + 1 + (sum >> 8)) >> 8);
        }
        if (s->hasBlend)
            color[i] = BlendPair(s, color[i], Widen(UnpackFour(LoadWords(&pixels[i / 2 * 4]), s->format), i & 1), fixed);
        if (s->hasDither) {
            const int first = dither >> (g->x[i * 2] & 3) * 4 & 15, second = dither >> (g->x[i * 2 + 1] & 3) * 4 & 15;
            color[i] = LimitParts((SignedParts)(color[i] + RepeatPart(first - (first >> 3) * 16, second - (second >> 3) * 16)));
        }
    }
    for (i = 0; i < PAIRS; i += 2) {
        const Words packed = PackFour(Narrow(color[i], color[i + 1]), s->format);
        memcpy(&pixels[i * 2], &packed, sizeof(packed));
    }
    WriteGroup(s, g, y, pixels, shown);
}

static int IsFlat(const float *step)
{
    return step[PLANE_COLOR] == 0 && step[PLANE_COLOR + 1] == 0 && step[PLANE_COLOR + 2] == 0 && step[PLANE_COLOR + 3] == 0;
}

static inline Ints ToColor(Floats value)
{
    Ints color = __builtin_convertvector(value + 0.5f, Ints);
    const Ints isMore = color > 255;
    color &= ~(color < 0);
    return (color & ~isMore) | (isMore & 255);
}

// Does the same as DrawSpan for the settings nearly everything is drawn with.
static void DrawGroups(const Setup *s, int y, int from, int to, const float *value, const float *step, int level, int isLinear, Sampler sampler)
{
    const uint16_t *depth = &s->depth[y * s->depthStride];
    const float scale = 16.0f / (1 << level);
    const uint32_t back = isLinear ? 8 : 0;
    const int least = s->minDepth, most = s->maxDepth;
    const int passes = s->depthPasses, hasFog = s->hasFog;
    const Floats placeStep = {step[PLANE_Z], step[PLANE_U], step[PLANE_V], step[PLANE_Q]};
    const Floats colorStep = {step[PLANE_COLOR], step[PLANE_COLOR + 1], step[PLANE_COLOR + 2], step[PLANE_COLOR + 3]};
    Floats place = {value[PLANE_Z], value[PLANE_U], value[PLANE_V], value[PLANE_Q]};
    Floats color = {value[PLANE_COLOR], value[PLANE_COLOR + 1], value[PLANE_COLOR + 2], value[PLANE_COLOR + 3]};
    float fog = value[PLANE_FOG];
    Group g;
    int x = from;
    memset(&g, 0, sizeof(g));
    g.places.clampU = s->clampU;
    g.places.clampV = s->clampV;
    while (x < to) {
        int count = 0;
        for (; x < to && count < GROUP; x++) {
            const int z = (int)place[0];
            if (z >= least && z <= most && passes >> ((z > depth[x]) - (z < depth[x]) + 1) & 1) {
                g.x[count] = x;
                g.z[count] = z;
                g.color[count] = ToColor(color);
                if (hasFog)
                    g.fog[count] = Clamp((int)fog);
                if (sampler) {
                    const Floats at = place * (1 / place[3]) * scale;
                    Ints whole = __builtin_convertvector(at, Ints);
                    // Without a sign, because a place far outside can be the lowest number there is.
                    whole = (Ints)((Words)whole + (Words)(at < __builtin_convertvector(whole, Floats)) - back);
                    g.places.u[count] = whole[1];
                    g.places.v[count] = whole[2];
                }
                count++;
            }
            place += placeStep;
            color += colorStep;
            fog += step[PLANE_FOG];
        }
        g.count = count;
        if (count)
            DrawGroup(s, &g, y, &s->levels[level], isLinear, sampler);
    }
}

// Clearing with one colour
static void FillSpan(const Setup *s, int y, int from, int to, const float *value)
{
    int color[4];
    int i, x;
    for (i = 0; i < 4; i++)
        color[i] = Clamp((int)(value[PLANE_COLOR + i] + 0.5f));
    if (s->format == GE_FORMAT_8888 || !s->clearsColor || !s->clearsAlpha) {
        for (x = from; x < to; x++)
            ClearPixel(s, x, y, (int)value[PLANE_Z], color);
    } else {
        uint16_t *frame = (uint16_t *)s->frame + y * s->frameStride;
        uint16_t *depth = s->depth + y * s->depthStride;
        const uint16_t pixel = Pack(color[0] | color[1] << 8 | color[2] << 16 | (uint32_t)color[3] << 24, s->format);
        const uint16_t z = (int)value[PLANE_Z];
        for (x = from; x < to; x++)
            frame[x] = pixel;
        for (x = from; s->clearsDepth && x < to; x++)
            depth[x] = z;
    }
}

static void DrawSpan(const Setup *s, int y, int from, int to, float *value, const float *step, int level, int isLinear)
{
    int hasSpecular = s->hasSpecular;
    int canHideEarly = s->canHideEarly;
    const uint16_t *depth = &s->depth[y * s->depthStride];
    int x;
    int i;
    if (s->isCommon && !s_IsReadingFrame) {
        const Sampler sampler = s->hasTexture ? Texture_FindSampler(s->fetch, isLinear) : 0;
        if (sampler || !s->hasTexture) {
            DrawGroups(s, y, from, to, value, step, level, isLinear, sampler);
            return;
        }
    }
    if (s->isClear && !s_IsReadingFrame && !step[PLANE_Z] && IsFlat(step)) {
        FillSpan(s, y, from, to, value);
        return;
    }
    for (x = from; x < to; x++) {
        int color[4];
        int specular[3];
        if (canHideEarly && !Compare(s->depthTest, (int)value[PLANE_Z], depth[x]))
            goto next;
        for (i = 0; i < 4; i++)
            color[i] = Clamp((int)(value[PLANE_COLOR + i] + 0.5f));
        for (i = 0; hasSpecular && i < 3; i++)
            specular[i] = Clamp((int)(value[PLANE_SPECULAR + i] + 0.5f));
        if (s->isClear) {
            ClearPixel(s, x, y, (int)value[PLANE_Z], color);
        } else {
            if (s->hasTexture) {
                float w = 1 / value[PLANE_Q];
                ApplyTexture(s, color, Sample(s, value[PLANE_U] * w, value[PLANE_V] * w, level, isLinear));
            }
            DrawPixel(s, x, y, (int)value[PLANE_Z], color, hasSpecular ? specular : 0, Clamp((int)value[PLANE_FOG]));
        }
    next:
        for (i = 0; i < PLANE_SPECULAR; i++)
            value[i] += step[i];
        for (; hasSpecular && i < PLANE_COUNT; i++)
            value[i] += step[i];
    }
}

static int ToFixed(float value)
{
    return Floor(value * 16 + 0.5f);
}

// Several threads share the work: each one draws all shapes, but only its own bands of rows. So every row is drawn by one
// thread in the order of the game, and the picture is the same with any number of threads.
static int OwnsRow(int row, int worker)
{
    return s_ActiveWorkers == 1 || row / BAND_ROWS % s_ActiveWorkers == worker;
}

static int HasRows(int top, int bottom, int worker)
{
    int band;
    if (s_ActiveWorkers == 1)
        return top <= bottom;
    for (band = top / BAND_ROWS; band <= bottom / BAND_ROWS; band++) {
        if (band % s_ActiveWorkers == worker)
            return 1;
    }
    return 0;
}

// An edge of a triangle. A point is inside when dx * (its y - y) - dy * (its x - x) is at least the bias. All of it is exact in a double.
typedef struct Edge {
    double first, perRow, perColumn;
} Edge;

static Edge GetEdge(int x, int y, int nextX, int nextY)
{
    const double dx = (double)nextX - x, dy = (double)nextY - y;
    const int bias = dy < 0 || (dy == 0 && dx > 0) ? 0 : 1;
    // For the middle of the first pixel, which is at 8 sixteenths
    const Edge edge = {dx * (8.0 - y) - dy * (8.0 - x) - bias, dx * 16, dy * 16};
    return edge;
}

static void LimitSpan(const Edge *edge, int row, int *from, int *to)
{
    const double rest = edge->first + edge->perRow * row;
    double limit;
    if (edge->perColumn == 0) {
        if (rest < 0)
            *to = *from;
        return;
    }
    limit = rest / edge->perColumn;
    if (edge->perColumn > 0) {
        if (limit < *from)
            *to = *from;
        else if (limit < *to)
            *to = (int)limit + 1;
    } else if (limit >= *to) {
        *from = *to;
    } else if (limit > *from) {
        *from = (int)limit;
        *from += *from < limit;
    }
}

static void DrawTriangle(const Setup *s, const GeVertex *a, const GeVertex *b, const GeVertex *c, int worker)
{
    float values[3][PLANE_COUNT];
    float stepX[PLANE_COUNT];
    float stepY[PLANE_COUNT];
    float middle[PLANE_COUNT];
    Edge edges[3];
    int x[3] = {ToFixed(a->x), ToFixed(b->x), ToFixed(c->x)};
    int y[3] = {ToFixed(a->y), ToFixed(b->y), ToFixed(c->y)};
    int64_t area = (int64_t)(x[1] - x[0]) * (y[2] - y[0]) - (int64_t)(x[2] - x[0]) * (y[1] - y[0]);
    float ax, ay, bx, by, whole;
    int top, bottom, row, i;
    int isLinear = s->isLinear;
    int level = 0;
    if (!area)
        return;
    top = Max(s->top, (Min(y[0], Min(y[1], y[2])) + 7) >> 4);
    bottom = Min(s->bottom, (Max(y[0], Max(y[1], y[2])) - 8) >> 4);
    if (!HasRows(top, bottom, worker))
        return;
    if (s->hidesFace && (area > 0) != s->shownFace)
        return;
    Gather(a, values[0]);
    Gather(b, values[1]);
    Gather(c, values[2]);
    if (!s->isSmooth) {
        for (i = PLANE_COLOR; i < PLANE_COUNT; i++)
            values[0][i] = values[1][i] = values[2][i];
    }
    ax = (x[1] - x[0]) / 16.0f;
    ay = (y[1] - y[0]) / 16.0f;
    bx = (x[2] - x[0]) / 16.0f;
    by = (y[2] - y[0]) / 16.0f;
    whole = ax * by - bx * ay;
    for (i = 0; i < PLANE_COUNT; i++) {
        float first = values[1][i] - values[0][i];
        float second = values[2][i] - values[0][i];
        stepX[i] = (first * by - second * ay) / whole;
        stepY[i] = (second * ax - first * bx) / whole;
        middle[i] = (values[0][i] + values[1][i] + values[2][i]) / 3;
    }
    if (s->hasTexture && s->levelCount > 1)
        level = PickLevel(s, middle, stepX, stepY, &isLinear);
    if (area < 0) {
        int swap = x[1];
        x[1] = x[2];
        x[2] = swap;
        swap = y[1];
        y[1] = y[2];
        y[2] = swap;
    }
    // A pixel belongs to the triangle when its centre does; a centre on an edge counts for the left and the upper edge only.
    for (i = 0; i < 3; i++)
        edges[i] = GetEdge(x[i], y[i], x[(i + 1) % 3], y[(i + 1) % 3]);
    for (row = top; row <= bottom; row++) {
        int from = s->left;
        int to = s->right + 1;
        float value[PLANE_COUNT];
        if (!OwnsRow(row, worker))
            continue;
        for (i = 0; i < 3 && from < to; i++)
            LimitSpan(&edges[i], row, &from, &to);
        if (from >= to)
            continue;
        for (i = 0; i < PLANE_COUNT; i++)
            value[i] = values[0][i] + stepX[i] * (from + 0.5f - x[0] / 16.0f) + stepY[i] * (row + 0.5f - y[0] / 16.0f);
        DrawSpan(s, row, from, to, value, stepX, level, isLinear);
    }
}

// A rectangle from two corners. Depth and colours come from the second one.
static void DrawSprite(const Setup *s, const GeVertex *a, const GeVertex *b, int worker)
{
    float stepX[PLANE_COUNT] = {0};
    float stepY[PLANE_COUNT] = {0};
    float start[PLANE_COUNT];
    float width = b->x - a->x;
    float height = b->y - a->y;
    float u = b->u / b->q - a->u / a->q;
    float v = b->v / b->q - a->v / a->q;
    int left = Max(s->left, (ToFixed(fminf(a->x, b->x)) + 7) >> 4);
    int right = Min(s->right + 1, (ToFixed(fmaxf(a->x, b->x)) + 7) >> 4);
    int top = Max(s->top, (ToFixed(fminf(a->y, b->y)) + 7) >> 4);
    int bottom = Min(s->bottom + 1, (ToFixed(fmaxf(a->y, b->y)) + 7) >> 4);
    int isLinear = s->isLinear;
    int level = 0;
    int row, i;
    if (width == 0 || height == 0)
        return;
    Gather(b, start);
    start[PLANE_U] = a->u / a->q;
    start[PLANE_V] = a->v / a->q;
    start[PLANE_Q] = 1;
    // With the corners on the other diagonal the picture lies on its side.
    if ((width < 0) != (height < 0)) {
        stepY[PLANE_U] = u / height;
        stepX[PLANE_V] = v / width;
    } else {
        stepX[PLANE_U] = u / width;
        stepY[PLANE_V] = v / height;
    }
    if (s->hasTexture && s->levelCount > 1)
        level = PickLevel(s, start, stepX, stepY, &isLinear);
    for (row = top; row < bottom; row++) {
        float value[PLANE_COUNT];
        if (!OwnsRow(row, worker))
            continue;
        for (i = 0; i < PLANE_COUNT; i++)
            value[i] = start[i] + stepX[i] * (left + 0.5f - a->x) + stepY[i] * (row + 0.5f - a->y);
        DrawSpan(s, row, left, right, value, stepX, level, isLinear);
    }
}

static void DrawPoint(const Setup *s, const GeVertex *a, int worker)
{
    static const float none[PLANE_COUNT];
    float value[PLANE_COUNT];
    int x = Floor(a->x);
    int y = Floor(a->y);
    if (x < s->left || x > s->right || y < s->top || y > s->bottom || !OwnsRow(y, worker))
        return;
    Gather(a, value);
    DrawSpan(s, y, x, x + 1, value, none, 0, s->isLinear);
}

static void DrawLine(const Setup *s, const GeVertex *a, const GeVertex *b, int worker)
{
    static const float none[PLANE_COUNT];
    float first[PLANE_COUNT];
    float last[PLANE_COUNT];
    float width = b->x - a->x;
    float height = b->y - a->y;
    int count = (int)ceilf(fmaxf(fabsf(width), fabsf(height)));
    int step, i;
    Gather(a, first);
    Gather(b, last);
    if (!s->isSmooth)
        memcpy(&first[PLANE_COLOR], &last[PLANE_COLOR], (PLANE_COUNT - PLANE_COLOR) * sizeof(float));
    for (step = 0; step < count; step++) {
        float t = (step + 0.5f) / count;
        float value[PLANE_COUNT];
        int x = Floor(a->x + width * t);
        int y = Floor(a->y + height * t);
        if (x < s->left || x > s->right || y < s->top || y > s->bottom || !OwnsRow(y, worker))
            continue;
        for (i = 0; i < PLANE_COUNT; i++)
            value[i] = first[i] + (last[i] - first[i]) * t;
        DrawSpan(s, y, x, x + 1, value, none, 0, s->isLinear);
    }
}

static void DrawBatch(const Batch *batch, int worker)
{
    const Setup *s = &batch->setup;
    int i;
    for (i = 0; i < batch->shapeCount; i++) {
        const Shape *shape = &s_Shapes[batch->firstShape + i];
        const GeVertex *corners = shape->corners;
        switch (shape->kind) {
        case SHAPE_POINT:
            DrawPoint(s, &corners[0], worker);
            break;
        case SHAPE_LINE:
            DrawLine(s, &corners[0], &corners[1], worker);
            break;
        case SHAPE_SPRITE:
            DrawSprite(s, &corners[0], &corners[1], worker);
            break;
        default:
            DrawTriangle(s, &corners[0], &corners[1], &corners[2], worker);
            break;
        }
    }
}

static void DrawBatches(int worker)
{
    int i;
    for (i = 0; i < s_BatchCount; i++)
        DrawBatch(&s_Batches[i], worker);
}

static void RunWorker(void *argument)
{
    int worker = (int)(intptr_t)argument;
    for (;;) {
        Platform_WaitSignal(s_Start[worker]);
        DrawBatches(worker);
        Platform_RaiseSignal(s_Done);
    }
}

static void StartWorkers(void)
{
    int count = Min(Platform_GetCoreCount() - 1, MAX_WORKERS);
    s_Done = Platform_NewSignal();
    s_WorkerCount = 1;
    while (s_WorkerCount < count) {
        s_Start[s_WorkerCount] = Platform_NewSignal();
        if (!Platform_StartThread(RunWorker, (void *)(intptr_t)s_WorkerCount, WORKER_STACK))
            break;
        s_WorkerCount++;
    }
}

static void DrawWaiting(int workers)
{
    int i;
    s_ActiveWorkers = workers;
    for (i = 1; i < workers; i++)
        Platform_RaiseSignal(s_Start[i]);
    DrawBatches(0);
    for (i = 1; i < workers; i++)
        Platform_WaitSignal(s_Done);
    // The newest palette stays: the command being set up may use it.
    if (s_Palette)
        memcpy(s_Palettes[0], s_Palettes[s_Palette], sizeof(s_Palettes[0]));
    s_Palette = 0;
    for (i = 0; i < MAX_LEVELS; i++)
        s_Next.levels[i].palette = s_Palettes[0];
    s_BatchCount = 0;
    s_RowCount = 0;
    s_ShapeCount = 0;
    s_PixelEstimate = 0;
}

static void DrawOntoItself(void)
{
    s_IsReadingFrame = 1;
    DrawWaiting(1);
    s_IsReadingFrame = 0;
}

static void Flush(void)
{
    if (!s_BatchCount)
        return;
    if (!s_WorkerCount)
        StartWorkers();
    DrawWaiting(s_PixelEstimate < FEW_PIXELS ? 1 : s_WorkerCount);
}

static void AddBatch(void)
{
    Batch *batch;
    int first = s_BatchCount ? s_Batches[s_BatchCount - 1].firstShape + s_Batches[s_BatchCount - 1].shapeCount : 0;
    if (first == s_ShapeCount)
        return;
    batch = &s_Batches[s_BatchCount++];
    batch->setup = s_Next;
    s_RowCount = Max(s_RowCount, s_Next.bottom + 1);
    batch->firstShape = first;
    batch->shapeCount = s_ShapeCount - first;
}

static void End(void)
{
    AddBatch();
    if (s_BatchCount && ReadsFrame())
        DrawOntoItself();
    else if (s_BatchCount == MAX_BATCHES)
        Flush();
}

static float Limit(float value, int from, int to)
{
    return value < from ? from : value > to ? to : value;
}

static void AddShape(ShapeKind kind, const GeVertex *a, const GeVertex *b, const GeVertex *c)
{
    Shape *shape;
    float left = Limit(fminf(a->x, fminf(b->x, c->x)), s_Next.left, s_Next.right);
    float right = Limit(fmaxf(a->x, fmaxf(b->x, c->x)), s_Next.left, s_Next.right);
    float top = Limit(fminf(a->y, fminf(b->y, c->y)), s_Next.top, s_Next.bottom);
    float bottom = Limit(fmaxf(a->y, fmaxf(b->y, c->y)), s_Next.top, s_Next.bottom);
    if (s_ShapeCount == MAX_SHAPES) {
        AddBatch();
        if (ReadsFrame())
            DrawOntoItself();
        else
            Flush();
    }
    shape = &s_Shapes[s_ShapeCount++];
    shape->kind = kind;
    shape->corners[0] = *a;
    shape->corners[1] = *b;
    shape->corners[2] = *c;
    s_PixelEstimate += (right - left) * (bottom - top);
}

static void AddTriangle(const GeVertex *a, const GeVertex *b, const GeVertex *c)
{
    AddShape(SHAPE_TRIANGLE, a, b, c);
}

static void AddSprite(const GeVertex *a, const GeVertex *b)
{
    AddShape(SHAPE_SPRITE, a, b, b);
}

static void AddLine(const GeVertex *a, const GeVertex *b)
{
    AddShape(SHAPE_LINE, a, b, b);
}

static void AddPoint(const GeVertex *a)
{
    AddShape(SHAPE_POINT, a, a, a);
}

// Copies a rectangle of pixels between two places in memory.
static void Copy(void)
{
    int size = Ge_Bits(GE_COPY_START, 0, 1) ? 4 : 2;
    int fromStride = Ge_Bits(GE_COPY_SOURCE_STRIDE, 0, 11) * size;
    int toStride = Ge_Bits(GE_COPY_TARGET_STRIDE, 0, 11) * size;
    int width = (Ge_Bits(GE_COPY_SIZE, 0, 10) + 1) * size;
    int height = Ge_Bits(GE_COPY_SIZE, 10, 10) + 1;
    const uint8_t *from = Ge_GetPointer(Ge_Bits(GE_COPY_SOURCE, 0, 24) | Ge_Bits(GE_COPY_SOURCE_STRIDE, 16, 8) << 24);
    uint8_t *to = Ge_GetPointer(Ge_Bits(GE_COPY_TARGET, 0, 24) | Ge_Bits(GE_COPY_TARGET_STRIDE, 16, 8) << 24);
    if (!Kernel_IsGameAddress(Address_Of(from)) || !Kernel_IsGameAddress(Address_Of(to)))
        return;
    Flush();
    from += Ge_Bits(GE_COPY_SOURCE_POSITION, 10, 10) * fromStride + Ge_Bits(GE_COPY_SOURCE_POSITION, 0, 10) * size;
    to += Ge_Bits(GE_COPY_TARGET_POSITION, 10, 10) * toStride + Ge_Bits(GE_COPY_TARGET_POSITION, 0, 10) * size;
    while (height--) {
        memmove(to, from, width);
        from += fromStride;
        to += toStride;
    }
}

static void Show(const void *frame, int stride, int format)
{
    static uint32_t picture[SCREEN_WIDTH * SCREEN_HEIGHT];
    int x, y;
    Flush();
    Symbols_Update();
    for (y = 0; y < SCREEN_HEIGHT; y++) {
        for (x = 0; x < SCREEN_WIDTH; x++) {
            int at = y * stride + x;
            uint32_t pixel = format == GE_FORMAT_8888 ? ((const uint32_t *)frame)[at] : ((const uint16_t *)frame)[at];
            picture[y * SCREEN_WIDTH + x] = Ge_Unpack(pixel, format);
        }
    }
    Kernel_CountPicture();
    Platform_Present(picture, SCREEN_WIDTH, SCREEN_HEIGHT);
}

const Renderer g_SoftwareRenderer = {Begin, End, 0, Flush, AddTriangle, AddSprite, AddLine, AddPoint, Copy, Show, 0};
