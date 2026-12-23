#ifndef GAME_TEXTURE_H
#define GAME_TEXTURE_H

#include "game/vec.h"

#include "game/palette.h"

typedef struct Texture {
    int flags;
    int f4;
    void *image;
    void *palette;
} Texture;

#endif
