#ifndef GAME_TEXTURE_H
#define GAME_TEXTURE_H

#include "game/vec.h"

#include "game/palette.h"

// The image is a set of tiles and a map of them.
enum TexImageFlag {
    TEX_IMAGE_TILED = 1
};

typedef struct Texture {
    int imageCount;
    int paletteCount;
    struct TexImage *image;
    struct Palette *palette;
} Texture;

typedef struct TexImage {
    unsigned short format;
    unsigned short swizzled;
    unsigned short width;
    unsigned short height;
    unsigned short bufferWidth;
    unsigned short fA;
    int size;
    void *data;
    int flags;
    void *palette;
    int f1C;
} TexImage;

#endif
