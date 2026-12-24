#ifndef GAME_EFFECT_TEXTURE_H
#define GAME_EFFECT_TEXTURE_H

#include "game/vec.h"

typedef struct EffectTexture {
    void *data;
    signed char id;
    char pad5[0x3];
    int f8;
    int width;
    int height;
    int halfWidth;
} EffectTexture;

#endif
