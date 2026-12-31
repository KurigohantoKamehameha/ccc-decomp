#ifndef GAME_EFFECT_TRACK_H
#define GAME_EFFECT_TRACK_H

#include "game/ref.h"
#include "game/vec.h"

enum EffectTrackFlag {
    EFFECT_TRACK_STARTED = 1,
    EFFECT_TRACK_LIT = 2,
    EFFECT_TRACK_ENDING = 4
};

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
    REF(EffectTrack) items;
    int capacity;
    int count;
    int last;
} EffectTrackPool;

#endif
