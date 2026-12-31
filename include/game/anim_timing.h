#ifndef GAME_ANIM_TIMING_H
#define GAME_ANIM_TIMING_H

#include "game/ref.h"


enum AnimTimingFlag {
    ANIM_TIMING_RELOCATED = 1
};

typedef struct AnimTiming {
    float frameCount;
    float frameTime;
    int trackCount;
    REF(void) tracks;
    unsigned int flags;
} AnimTiming;

#endif
