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

typedef uint32_t (*Fetch)(const Level *level, int u, int v);

void Texture_LoadPalette(void);
// How many bytes were loaded last.
int Texture_GetPaletteSize(void);
int Texture_UsesPalette(void);
// Whether the colours changed since the last call.
int Texture_IsPaletteNew(void);
void Texture_ReadPalette(uint32_t colors[256]);
// Takes the texture from the registers. Returns the number of levels, 0 when it lies outside the game's memory.
int Texture_Read(Level levels[MAX_LEVELS], const uint32_t *palette, Fetch *fetch);

#endif
