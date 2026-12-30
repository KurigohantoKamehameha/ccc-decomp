// Fills pixels the way the PSP's graphics chip does, with the same textures, tests and blending, into the game's own video memory.
#include "../platform/platform.h"
#include "ge.h"
#include "kernel.h"

#include <math.h>
#include <string.h>

#define MAX_LEVELS 8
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

typedef struct Level {
    const uint8_t *pixels;
    int stride;
    int width;
    int height;
    const uint32_t *palette;
    int paletteShift;
} Level;

typedef uint32_t (*Fetch)(const Level *level, int u, int v);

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
static uint32_t s_PaletteFormat;
static int s_IsPaletteOld = 1;

static int Max(int a, int b)
{
    return a > b ? a : b;
}

static int Min(int a, int b)
{
    return a < b ? a : b;
}

static int Expand5(int value)
{
    return value << 3 | value >> 2;
}

uint32_t Ge_Unpack(uint32_t p, int format)
{
    switch (format) {
    case GE_FORMAT_5650:
        return Expand5(p & 31) | ((p >> 5 & 63) << 2 | (p >> 9 & 3)) << 8 | Expand5(p >> 11 & 31) << 16 | 0xFF000000;
    case GE_FORMAT_5551:
        return Expand5(p & 31) | Expand5(p >> 5 & 31) << 8 | Expand5(p >> 10 & 31) << 16 | (p & 0x8000 ? 0xFF000000 : 0);
    case GE_FORMAT_4444:
        return (p & 15) * 0x11 | (p >> 4 & 15) * 0x1100 | (p >> 8 & 15) * 0x110000 | (p >> 12 & 15) * 0x11000000u;
    default:
        return p;
    }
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

// Textures

static int GetOffset(const Level *level, int xBytes, int y)
{
    return y * level->stride + xBytes;
}

// Stored in blocks of 16 bytes and 8 rows.
static int GetBlockOffset(const Level *level, int xBytes, int y)
{
    return (y & ~7) * level->stride + (xBytes & ~15) * 8 + (y & 7) * 16 + (xBytes & 15);
}

#define DEFINE_FETCH(NAME, OFFSET) \
    static uint32_t Fetch5650##NAME(const Level *t, int u, int v) \
    { \
        return Ge_Unpack(*(const uint16_t *)(t->pixels + OFFSET(t, u * 2, v)), GE_FORMAT_5650); \
    } \
    static uint32_t Fetch5551##NAME(const Level *t, int u, int v) \
    { \
        return Ge_Unpack(*(const uint16_t *)(t->pixels + OFFSET(t, u * 2, v)), GE_FORMAT_5551); \
    } \
    static uint32_t Fetch4444##NAME(const Level *t, int u, int v) \
    { \
        return Ge_Unpack(*(const uint16_t *)(t->pixels + OFFSET(t, u * 2, v)), GE_FORMAT_4444); \
    } \
    static uint32_t Fetch8888##NAME(const Level *t, int u, int v) \
    { \
        return *(const uint32_t *)(t->pixels + OFFSET(t, u * 4, v)); \
    } \
    static uint32_t FetchPalette4##NAME(const Level *t, int u, int v) \
    { \
        return ReadPalette(t, t->pixels[OFFSET(t, u >> 1, v)] >> (u & 1) * 4 & 15); \
    } \
    static uint32_t FetchPalette8##NAME(const Level *t, int u, int v) \
    { \
        return ReadPalette(t, t->pixels[OFFSET(t, u, v)]); \
    } \
    static uint32_t FetchPalette16##NAME(const Level *t, int u, int v) \
    { \
        return ReadPalette(t, *(const uint16_t *)(t->pixels + OFFSET(t, u * 2, v))); \
    } \
    static uint32_t FetchPalette32##NAME(const Level *t, int u, int v) \
    { \
        return ReadPalette(t, *(const uint32_t *)(t->pixels + OFFSET(t, u * 4, v))); \
    }

static inline uint32_t ReadPalette(const Level *level, uint32_t index)
{
    return level->palette[index >> level->paletteShift & 0xFF];
}

DEFINE_FETCH(Rows, GetOffset)
DEFINE_FETCH(Blocks, GetBlockOffset)

static uint32_t MixThirds(uint32_t a, uint32_t b, int shareOfB, int whole)
{
    uint32_t out = 0;
    int i;
    for (i = 0; i < 24; i += 8)
        out |= ((a >> i & 0xFF) * (whole - shareOfB) + (b >> i & 0xFF) * shareOfB) / whole << i;
    return out;
}

// The PSP stores the pixel rows of a block before its two colours, and those with red in the lowest bits last.
static uint32_t FetchColorBlock(const uint8_t *block, int u, int v, int isOpaque)
{
    const uint16_t *colors = (const uint16_t *)(block + 4);
    int which = block[v & 3] >> (u & 3) * 2 & 3;
    uint32_t ends[2];
    int i;
    for (i = 0; i < 2; i++)
        ends[i] = Expand5(colors[i] >> 11) | ((colors[i] >> 5 & 63) << 2 | (colors[i] >> 9 & 3)) << 8 | Expand5(colors[i] & 31) << 16;
    if (which < 2)
        return ends[which] | 0xFF000000;
    if (isOpaque || colors[0] > colors[1])
        return MixThirds(ends[0], ends[1], which - 1, 3) | 0xFF000000;
    return which == 2 ? MixThirds(ends[0], ends[1], 1, 2) | 0xFF000000 : 0;
}

static const uint8_t *GetBlock(const Level *t, int u, int v, int size)
{
    return t->pixels + ((v >> 2) * (t->stride >> 2) + (u >> 2)) * size;
}

static uint32_t FetchDxt1(const Level *t, int u, int v)
{
    return FetchColorBlock(GetBlock(t, u, v, 8), u, v, 0);
}

static uint32_t FetchDxt3(const Level *t, int u, int v)
{
    const uint8_t *block = GetBlock(t, u, v, 16);
    uint32_t alpha = ((const uint16_t *)(block + 8))[v & 3] >> (u & 3) * 4 & 15;
    return (FetchColorBlock(block, u, v, 1) & 0xFFFFFF) | alpha * 0x11000000u;
}

static uint32_t FetchDxt5(const Level *t, int u, int v)
{
    const uint8_t *block = GetBlock(t, u, v, 16);
    uint64_t bits = *(const uint32_t *)(block + 8) | (uint64_t)*(const uint16_t *)(block + 12) << 32;
    int first = block[14];
    int second = block[15];
    int which = bits >> ((v & 3) * 4 + (u & 3)) * 3 & 7;
    uint32_t alpha;
    if (which < 2)
        alpha = which ? second : first;
    else if (first > second)
        alpha = (first * (8 - which) + second * (which - 1)) / 7;
    else
        alpha = which == 6 ? 0 : which == 7 ? 255 : (first * (6 - which) + second * (which - 1)) / 5;
    return (FetchColorBlock(block, u, v, 1) & 0xFFFFFF) | alpha << 24;
}

// The library's floorf is a slow call on processors that cannot be assumed to have an instruction for it.
static inline int Floor(float value)
{
    int whole = (int)value;
    return whole - (value < (float)whole);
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
        u = ldexpf(u, -level);
        v = ldexpf(v, -level);
    }
    if (!isLinear)
        return s->fetch(t, Wrap(Floor(u), t->width, s->clampU), Wrap(Floor(v), t->height, s->clampV));
    x = Floor(u * 16) - 8;
    y = Floor(v * 16) - 8;
    shareX = x & 15;
    shareY = y & 15;
    nextX = Wrap((x >> 4) + 1, t->width, s->clampU);
    nextY = Wrap((y >> 4) + 1, t->height, s->clampV);
    x = Wrap(x >> 4, t->width, s->clampU);
    y = Wrap(y >> 4, t->height, s->clampV);
    return Mix4(Mix4(s->fetch(t, x, y), s->fetch(t, nextX, y), shareX), Mix4(s->fetch(t, x, nextY), s->fetch(t, nextX, nextY), shareX), shareY);
}

void Raster_LoadPalette(void)
{
    uint32_t address = Ge_Bits(GE_PALETTE_ADDRESS, 0, 24) | Ge_Bits(GE_PALETTE_ADDRESS_HIGH, 16, 4) << 24;
    uint32_t size = Ge_Bits(GE_LOAD_PALETTE, 0, 6) * 32;
    if (size > sizeof(g_Ge.palette))
        size = sizeof(g_Ge.palette);
    if (Kernel_IsGameAddress(address))
        memcpy(g_Ge.palette, Ge_GetPointer(address), size);
    s_IsPaletteOld = 1;
}

static uint32_t UnpackPaletteColor(uint32_t index)
{
    int format = Ge_Bits(GE_PALETTE_FORMAT, 0, 2);
    index = (index & Ge_Bits(GE_PALETTE_FORMAT, 8, 8)) | Ge_Bits(GE_PALETTE_FORMAT, 16, 5) << 4;
    if (format == GE_FORMAT_8888)
        return ((const uint32_t *)g_Ge.palette)[index & 0xFF];
    return Ge_Unpack(((const uint16_t *)g_Ge.palette)[index & 0x1FF], format);
}

static void SetUpTexture(void)
{
    static const Fetch rows[8] = {Fetch5650Rows, Fetch5551Rows, Fetch4444Rows, Fetch8888Rows, FetchPalette4Rows, FetchPalette8Rows,
        FetchPalette16Rows, FetchPalette32Rows};
    static const Fetch blocks[8] = {Fetch5650Blocks, Fetch5551Blocks, Fetch4444Blocks, Fetch8888Blocks, FetchPalette4Blocks,
        FetchPalette8Blocks, FetchPalette16Blocks, FetchPalette32Blocks};
    static const Fetch packed[4] = {FetchDxt1, FetchDxt3, FetchDxt5, FetchDxt5};
    static const int bits[8] = {16, 16, 16, 32, 4, 8, 16, 32};
    int format = Ge_Bits(GE_TEXTURE_FORMAT, 0, 4);
    int i;
    if (format >= 8)
        s_Next.fetch = packed[format & 3];
    else
        s_Next.fetch = Ge_Bits(GE_TEXTURE_MODE, 0, 1) ? blocks[format] : rows[format];
    if (format >= 4 && format < 8 && (s_IsPaletteOld || s_PaletteFormat != g_Ge.regs[GE_PALETTE_FORMAT])) {
        s_IsPaletteOld = 0;
        s_PaletteFormat = g_Ge.regs[GE_PALETTE_FORMAT];
        if (s_Palette == MAX_PALETTES - 1)
            Raster_Flush();
        s_Palette++;
        for (i = 0; i < 256; i++)
            s_Palettes[s_Palette][i] = UnpackPaletteColor(i);
    }
    s_Next.levelCount = Ge_Bits(GE_TEXTURE_FILTER, 2, 1) ? Ge_Bits(GE_TEXTURE_MODE, 16, 3) + 1 : 1;
    for (i = 0; i < s_Next.levelCount; i++) {
        uint32_t address = Ge_Bits(GE_TEXTURE_ADDRESS + i, 0, 24) | Ge_Bits(GE_TEXTURE_STRIDE + i, 16, 4) << 24;
        Level *level = &s_Next.levels[i];
        level->palette = s_Palettes[s_Palette];
        level->paletteShift = Ge_Bits(GE_PALETTE_FORMAT, 2, 5);
        level->pixels = Ge_GetPointer(address);
        level->stride = Ge_Bits(GE_TEXTURE_STRIDE + i, 0, 11);
        if (format < 8)
            level->stride = level->stride * bits[format] / 8;
        level->width = 1 << Ge_Bits(GE_TEXTURE_SIZE + i, 0, 4);
        level->height = 1 << Ge_Bits(GE_TEXTURE_SIZE + i, 8, 4);
        if (!Kernel_IsGameAddress((uint32_t)(uintptr_t)level->pixels)) {
            if (!i)
                s_Next.hasTexture = 0;
            else
                s_Next.levelCount = i;
            break;
        }
    }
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

void Raster_Begin(void)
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
        Raster_Flush();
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
    // Hidden pixels change nothing without a stencil, so they can leave early.
    if (!s->hasStencil && s->depthTest != FUNCTION_ALWAYS && !Compare(s->depthTest, z, *depth))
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
    if (s->hasBlend) {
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
    int count = hasSpecular ? PLANE_COUNT : PLANE_SPECULAR;
    int x;
    int i;
    for (x = from; x < to; x++) {
        int color[4];
        int specular[3];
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
        for (i = 0; i < count; i++)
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

void Raster_Flush(void)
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

void Raster_End(void)
{
    AddBatch();
    if (s_BatchCount && ReadsFrame())
        DrawWaiting(1);
    else if (s_BatchCount == MAX_BATCHES)
        Raster_Flush();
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
            Raster_Flush();
    }
    shape = &s_Shapes[s_ShapeCount++];
    shape->kind = kind;
    shape->corners[0] = *a;
    shape->corners[1] = *b;
    shape->corners[2] = *c;
    s_PixelEstimate += (right - left) * (bottom - top);
}

void Raster_DrawTriangle(const GeVertex *a, const GeVertex *b, const GeVertex *c)
{
    AddShape(SHAPE_TRIANGLE, a, b, c);
}

void Raster_DrawSprite(const GeVertex *a, const GeVertex *b)
{
    AddShape(SHAPE_SPRITE, a, b, b);
}

void Raster_DrawLine(const GeVertex *a, const GeVertex *b)
{
    AddShape(SHAPE_LINE, a, b, b);
}

void Raster_DrawPoint(const GeVertex *a)
{
    AddShape(SHAPE_POINT, a, a, a);
}

// Copies a rectangle of pixels between two places in memory.
void Raster_Copy(void)
{
    int size = Ge_Bits(GE_COPY_START, 0, 1) ? 4 : 2;
    int fromStride = Ge_Bits(GE_COPY_SOURCE_STRIDE, 0, 11) * size;
    int toStride = Ge_Bits(GE_COPY_TARGET_STRIDE, 0, 11) * size;
    int width = (Ge_Bits(GE_COPY_SIZE, 0, 10) + 1) * size;
    int height = Ge_Bits(GE_COPY_SIZE, 10, 10) + 1;
    const uint8_t *from = Ge_GetPointer(Ge_Bits(GE_COPY_SOURCE, 0, 24) | Ge_Bits(GE_COPY_SOURCE_STRIDE, 16, 8) << 24);
    uint8_t *to = Ge_GetPointer(Ge_Bits(GE_COPY_TARGET, 0, 24) | Ge_Bits(GE_COPY_TARGET_STRIDE, 16, 8) << 24);
    if (!Kernel_IsGameAddress((uint32_t)(uintptr_t)from) || !Kernel_IsGameAddress((uint32_t)(uintptr_t)to))
        return;
    Raster_Flush();
    from += Ge_Bits(GE_COPY_SOURCE_POSITION, 10, 10) * fromStride + Ge_Bits(GE_COPY_SOURCE_POSITION, 0, 10) * size;
    to += Ge_Bits(GE_COPY_TARGET_POSITION, 10, 10) * toStride + Ge_Bits(GE_COPY_TARGET_POSITION, 0, 10) * size;
    while (height--) {
        memmove(to, from, width);
        from += fromStride;
        to += toStride;
    }
}
