#ifndef GAME_EFFECT_TEXTURE_H
#define GAME_EFFECT_TEXTURE_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct EffectTexture {
    REF(void) data;
    signed char id;
    char pad5[0x3];
    int f8;
    int width;
    int height;
    int halfWidth;
    int halfHeight;
    char pad1C[0x14];
} EffectTexture;

#endif
