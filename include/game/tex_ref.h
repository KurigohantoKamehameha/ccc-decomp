#ifndef GAME_TEX_REF_H
#define GAME_TEX_REF_H

#include "game/ref.h"
#include "game/vec.h"

// Where the pixels of a TexRef come from.
enum TexRefFlag {
    TEX_REF_FIXED_CLUT = 1,
    TEX_REF_SCREEN = 2,
    TEX_REF_TEXTURE = 4,
    TEX_REF_PRIM_FILTER = 0x20
};

typedef struct Texture Texture;

typedef struct TexRef {
    int flags;
    int width;
    int height;
    int halfWidth;
    int halfHeight;
    REF(Texture) texture;
} TexRef;

#endif
