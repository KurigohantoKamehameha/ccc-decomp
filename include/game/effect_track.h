#ifndef GAME_EFFECT_TRACK_H
#define GAME_EFFECT_TRACK_H

#include "game/vec.h"

typedef struct EffectTrack {
    int f0;
    short f4;
    short f6;
    short emitterIds[32];
    short f48;
    unsigned char f4A;
    unsigned char f4B;
} EffectTrack;

#endif
