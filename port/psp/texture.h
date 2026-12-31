// Reads the game's textures for both renderers.
#ifndef PORT_TEXTURE_H
#define PORT_TEXTURE_H

#include "ge.h"

#define MAX_LEVELS 8

// A picture of a texture; the ones after the first are smaller versions for the distance. The stride is in bytes, and for
// packed formats in pixels.
typedef struct Level {
    const uint8_t *pixels;
    int stride;
    int width;
    int height;
    const uint32_t *palette;
    int paletteShift;
} Level;

static inline int Texture_Wrap(int value, int size, int isClamped)
{
    if (isClamped)
        return value < 0 ? 0 : value >= size ? size - 1 : value;
    return value & (size - 1);
}

// A share of 16 is all of the second colour.
static inline uint32_t Texture_Mix(uint32_t a, uint32_t b, int share)
{
    uint32_t low = ((a & 0xFF00FF) * (16 - share) + (b & 0xFF00FF) * share) >> 4 & 0xFF00FF;
    uint32_t high = ((a >> 8 & 0xFF00FF) * (16 - share) + (b >> 8 & 0xFF00FF) * share) << 4 & 0xFF00FF00;
    return low | high;
}

typedef uint32_t (*Fetch)(const Level *level, int u, int v);

// Reads the texels for a group of pixels. Places count in sixteenths of a texel. For smooth textures there are four lists, with the texel at
// the place and those to the right, below, and below to the right; otherwise only the first is filled.
#define GROUP 8
typedef struct Places {
    int u[GROUP], v[GROUP];
    int clampU, clampV;
} Places;
typedef void (*Sampler)(const Level *level, const Places *places, int count, uint32_t out[4][GROUP]);

void Texture_LoadPalette(void);
// How many bytes were loaded last.
int Texture_GetPaletteSize(void);
int Texture_UsesPalette(void);
// Whether the colours changed since the last call.
int Texture_IsPaletteNew(void);
void Texture_ReadPalette(uint32_t colors[256]);
// The fast way to do the same as a fetch for every pixel, or 0 when there is none.
Sampler Texture_FindSampler(Fetch fetch, int isLinear);
// Takes the texture from the registers. Returns the number of levels, 0 when it lies outside the game's memory.
int Texture_Read(Level levels[MAX_LEVELS], const uint32_t *palette, Fetch *fetch);

#endif
