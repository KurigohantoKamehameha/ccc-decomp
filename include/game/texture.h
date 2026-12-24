#ifndef GAME_TEXTURE_H
#define GAME_TEXTURE_H

#include "game/vec.h"

#include "game/palette.h"

typedef struct Texture {
    int imageCount;
    int paletteCount;
    void *image;
    void *palette;
} Texture;

#endif
