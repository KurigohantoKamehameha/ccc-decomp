#ifndef GAME_TEXTURE_H
#define GAME_TEXTURE_H

#include "game/ref.h"
#include "game/vec.h"

#include "game/palette.h"

// The image is a set of tiles and a map of them.
enum TexImageFlag {
    TEX_IMAGE_TILED = 1
};

typedef struct Texture {
    int imageCount;
    int paletteCount;
    REF(struct TexImage) image;
    REF(struct Palette) palette;
} Texture;

typedef struct TexImage {
    unsigned short format;
    unsigned short swizzled;
    unsigned short width;
    unsigned short height;
    unsigned short bufferWidth;
    unsigned short fA;
    int size;
    REF(void) data;
    int flags;
    REF(void) palette;
    int f1C;
} TexImage;

#endif
