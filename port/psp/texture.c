// The formats a texture can have in the game's memory, and the colours that belong to them.
#include "texture.h"

#include "kernel.h"

#include <string.h>

static int s_IsPaletteNew = 1;
static uint32_t s_PaletteFormat;
static int s_PaletteSize;

static int Expand5(int value)
{
    return value << 3 | value >> 2;
}

static inline uint32_t Unpack(uint32_t p, int format)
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

uint32_t Ge_Unpack(uint32_t p, int format)
{
    return Unpack(p, format);
}

static int GetOffset(const Level *level, int xBytes, int y)
{
    return y * level->stride + xBytes;
}

// Stored in blocks of 16 bytes and 8 rows.
static int GetBlockOffset(const Level *level, int xBytes, int y)
{
    return (y & ~7) * level->stride + (xBytes & ~15) * 8 + (y & 7) * 16 + (xBytes & 15);
}

static inline uint32_t ReadPalette(const Level *level, uint32_t index)
{
    return level->palette[index >> level->paletteShift & 0xFF];
}

// One format in one layout: a single texel, and groups of them with everything inlined
#define DEFINE_FORMAT(NAME, TEXEL) \
    static inline uint32_t Fetch##NAME(const Level *t, int u, int v) \
    { \
        return TEXEL; \
    } \
    static void SampleNear##NAME(const Level *t, const Places *p, int count, uint32_t out[4][GROUP]) \
    { \
        int i; \
        for (i = 0; i < count; i++) \
            out[0][i] = Fetch##NAME(t, Texture_Wrap(p->u[i] >> 4, t->width, p->clampU), Texture_Wrap(p->v[i] >> 4, t->height, p->clampV)); \
    } \
    static void SampleSmooth##NAME(const Level *t, const Places *p, int count, uint32_t out[4][GROUP]) \
    { \
        int i; \
        for (i = 0; i < count; i++) { \
            const int left = Texture_Wrap(p->u[i] >> 4, t->width, p->clampU), right = Texture_Wrap((p->u[i] >> 4) + 1, t->width, p->clampU); \
            const int top = Texture_Wrap(p->v[i] >> 4, t->height, p->clampV); \
            const int bottom = Texture_Wrap((p->v[i] >> 4) + 1, t->height, p->clampV); \
            out[0][i] = Fetch##NAME(t, left, top); \
            out[1][i] = Fetch##NAME(t, right, top); \
            out[2][i] = Fetch##NAME(t, left, bottom); \
            out[3][i] = Fetch##NAME(t, right, bottom); \
        } \
    }

#define DEFINE_LAYOUT(NAME, OFFSET) \
    DEFINE_FORMAT(5650##NAME, Unpack(*(const uint16_t *)(t->pixels + OFFSET(t, u * 2, v)), GE_FORMAT_5650)) \
    DEFINE_FORMAT(5551##NAME, Unpack(*(const uint16_t *)(t->pixels + OFFSET(t, u * 2, v)), GE_FORMAT_5551)) \
    DEFINE_FORMAT(4444##NAME, Unpack(*(const uint16_t *)(t->pixels + OFFSET(t, u * 2, v)), GE_FORMAT_4444)) \
    DEFINE_FORMAT(8888##NAME, *(const uint32_t *)(t->pixels + OFFSET(t, u * 4, v))) \
    DEFINE_FORMAT(Palette4##NAME, ReadPalette(t, t->pixels[OFFSET(t, u >> 1, v)] >> (u & 1) * 4 & 15)) \
    DEFINE_FORMAT(Palette8##NAME, ReadPalette(t, t->pixels[OFFSET(t, u, v)])) \
    DEFINE_FORMAT(Palette16##NAME, ReadPalette(t, *(const uint16_t *)(t->pixels + OFFSET(t, u * 2, v)))) \
    DEFINE_FORMAT(Palette32##NAME, ReadPalette(t, *(const uint32_t *)(t->pixels + OFFSET(t, u * 4, v))))

DEFINE_LAYOUT(Rows, GetOffset)
DEFINE_LAYOUT(Blocks, GetBlockOffset)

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

void Texture_LoadPalette(void)
{
    uint32_t address = Ge_Bits(GE_PALETTE_ADDRESS, 0, 24) | Ge_Bits(GE_PALETTE_ADDRESS_HIGH, 16, 4) << 24;
    uint32_t size = Ge_Bits(GE_LOAD_PALETTE, 0, 6) * 32;
    if (size > sizeof(g_Ge.palette))
        size = sizeof(g_Ge.palette);
    if (Kernel_IsGameAddress(address))
        memcpy(g_Ge.palette, Ge_GetPointer(address), size);
    s_IsPaletteNew = 1;
    s_PaletteSize = (int)size;
}

int Texture_GetPaletteSize(void)
{
    return s_PaletteSize;
}

static uint32_t UnpackPaletteColor(uint32_t index)
{
    int format = Ge_Bits(GE_PALETTE_FORMAT, 0, 2);
    index = (index & Ge_Bits(GE_PALETTE_FORMAT, 8, 8)) | Ge_Bits(GE_PALETTE_FORMAT, 16, 5) << 4;
    if (format == GE_FORMAT_8888)
        return ((const uint32_t *)g_Ge.palette)[index & 0xFF];
    return Ge_Unpack(((const uint16_t *)g_Ge.palette)[index & 0x1FF], format);
}

int Texture_UsesPalette(void)
{
    int format = Ge_Bits(GE_TEXTURE_FORMAT, 0, 4);
    return format >= 4 && format < 8;
}

int Texture_IsPaletteNew(void)
{
    int isNew = s_IsPaletteNew || s_PaletteFormat != g_Ge.regs[GE_PALETTE_FORMAT];
    s_IsPaletteNew = 0;
    s_PaletteFormat = g_Ge.regs[GE_PALETTE_FORMAT];
    return isNew;
}

void Texture_ReadPalette(uint32_t colors[256])
{
    int i;
    for (i = 0; i < 256; i++)
        colors[i] = UnpackPaletteColor(i);
}

typedef struct Format {
    Fetch fetch;
    Sampler near, smooth;
} Format;

#define FORMAT(NAME) {Fetch##NAME, SampleNear##NAME, SampleSmooth##NAME}
#define LAYOUT(NAME) \
    {FORMAT(5650##NAME), FORMAT(5551##NAME), FORMAT(4444##NAME), FORMAT(8888##NAME), FORMAT(Palette4##NAME), FORMAT(Palette8##NAME), \
        FORMAT(Palette16##NAME), FORMAT(Palette32##NAME)}

// By layout: in rows, in blocks
static const Format s_Formats[2][8] = {LAYOUT(Rows), LAYOUT(Blocks)};

Sampler Texture_FindSampler(Fetch fetch, int isLinear)
{
    int i;
    for (i = 0; i < 16; i++) {
        const Format *format = &s_Formats[i >> 3][i & 7];
        if (format->fetch == fetch)
            return isLinear ? format->smooth : format->near;
    }
    return 0;
}

int Texture_Read(Level levels[MAX_LEVELS], const uint32_t *palette, Fetch *fetch)
{
    static const Fetch packed[4] = {FetchDxt1, FetchDxt3, FetchDxt5, FetchDxt5};
    static const int bits[8] = {16, 16, 16, 32, 4, 8, 16, 32};
    int format = Ge_Bits(GE_TEXTURE_FORMAT, 0, 4);
    int count = Ge_Bits(GE_TEXTURE_FILTER, 2, 1) ? Ge_Bits(GE_TEXTURE_MODE, 16, 3) + 1 : 1;
    int i;
    if (format >= 8)
        *fetch = packed[format & 3];
    else
        *fetch = s_Formats[Ge_Bits(GE_TEXTURE_MODE, 0, 1)][format].fetch;
    for (i = 0; i < count; i++) {
        uint32_t address = Ge_Bits(GE_TEXTURE_ADDRESS + i, 0, 24) | Ge_Bits(GE_TEXTURE_STRIDE + i, 16, 4) << 24;
        Level *level = &levels[i];
        level->palette = palette;
        level->paletteShift = Ge_Bits(GE_PALETTE_FORMAT, 2, 5);
        level->pixels = Ge_GetPointer(address);
        level->stride = Ge_Bits(GE_TEXTURE_STRIDE + i, 0, 11);
        if (format < 8)
            level->stride = level->stride * bits[format] / 8;
        level->width = 1 << Ge_Bits(GE_TEXTURE_SIZE + i, 0, 4);
        level->height = 1 << Ge_Bits(GE_TEXTURE_SIZE + i, 8, 4);
        if (!Kernel_IsGameAddress(Address_Of(level->pixels)))
            return i;
    }
    return count;
}
