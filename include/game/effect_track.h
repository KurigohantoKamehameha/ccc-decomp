#ifndef GAME_EFFECT_TRACK_H
#define GAME_EFFECT_TRACK_H

#include "game/vec.h"

typedef struct EffectTrack {
    int data;
    short flags;
    short startFrame;
    short emitterIds[32];
    short id;
    unsigned char liveCount;
    unsigned char emitterCount;
} EffectTrack;

typedef struct EffectTrackPool {
    EffectTrack *items;
    int capacity;
    int count;
    int last;
} EffectTrackPool;

#endif
