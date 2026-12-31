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

static int Wrap(int value, int size, int isClamped)
{
    if (isClamped)
        return value < 0 ? 0 : value >= size ? size - 1 : value;
    return value & (size - 1);
}

static uint32_t Mix4(uint32_t a, uint32_t b, int share)
{
    uint32_t low = ((a & 0xFF00FF) * (16 - share) + (b & 0xFF00FF) * share) >> 4 & 0xFF00FF;
    uint32_t high = ((a >> 8 & 0xFF00FF) * (16 - share) + (b >> 8 & 0xFF00FF) * share) << 4 & 0xFF00FF00;
    return low | high;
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
        return s->fetch(t, Wrap(Floor(u), t->width, s->clampU), Wrap(Floor(v), t->height, s->clampV));
    x = (int)((uint32_t)Floor(u * 16) - 8);
    y = (int)((uint32_t)Floor(v * 16) - 8);
    shareX = x & 15;
    shareY = y & 15;
    nextX = Wrap((x >> 4) + 1, t->width, s->clampU);
    nextY = Wrap((y >> 4) + 1, t->height, s->clampV);
    x = Wrap(x >> 4, t->width, s->clampU);
    y = Wrap(y >> 4, t->height, s->clampV);
    return Mix4(Mix4(s->fetch(t, x, y), s->fetch(t, nextX, y), shareX), Mix4(s->fetch(t, x, nextY), s->fetch(t, nextX, nextY), shareX), shareY);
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

static void DrawSpan(const Setup *s, int y, int from, int to, float *value, const float *step, int level, int isLinear)
{
    int hasSpecular = s->hasSpecular;
    int canHideEarly = s->canHideEarly;
    const uint16_t *depth = &s->depth[y * s->depthStride];
    int x;
    int i;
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

static int64_t DivideUp(int64_t a, int64_t b)
{
    return a >= 0 ? (a + b - 1) / b : -(-a / b);
}

static int64_t DivideDown(int64_t a, int64_t b)
{
    return a >= 0 ? a / b : -((-a + b - 1) / b);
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

static void DrawTriangle(const Setup *s, const GeVertex *a, const GeVertex *b, const GeVertex *c, int worker)
{
    float values[3][PLANE_COUNT];
    float stepX[PLANE_COUNT];
    float stepY[PLANE_COUNT];
    float middle[PLANE_COUNT];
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
    for (row = top; row <= bottom; row++) {
        int from = s->left;
        int to = s->right + 1;
        float value[PLANE_COUNT];
        if (!OwnsRow(row, worker))
            continue;
        for (i = 0; i < 3 && from < to; i++) {
            int next = (i + 1) % 3;
            int64_t dx = x[next] - x[i];
            int64_t dy = y[next] - y[i];
            // Inside means dx * (py - y) - dy * (px - x) >= bias, with px = 16 * column + 8.
            int64_t bias = dy < 0 || (!dy && dx > 0) ? 0 : 1;
            int64_t rest = dx * (row * 16 + 8 - y[i]) - dy * (8 - x[i]) - bias;
            if (!dy) {
                if (rest < 0)
                    to = from;
            } else if (dy > 0) {
                int64_t limit = DivideDown(rest, dy * 16) + 1;
                if (limit < to)
                    to = (int)limit;
            } else {
                int64_t limit = DivideUp(-rest, -dy * 16);
                if (limit > from)
                    from = limit > to ? to : (int)limit;
            }
        }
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
        DrawWaiting(1);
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
            DrawWaiting(1);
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
