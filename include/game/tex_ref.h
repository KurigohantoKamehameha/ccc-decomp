#ifndef GAME_TEX_REF_H
#define GAME_TEX_REF_H

#include "game/vec.h"

typedef struct Texture Texture;

typedef struct TexRef {
    int flags;
    int width;
    int height;
    int halfWidth;
    int halfHeight;
    Texture *texture;
} TexRef;

#endif
