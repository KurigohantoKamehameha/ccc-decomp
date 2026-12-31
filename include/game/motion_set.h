#ifndef GAME_MOTION_SET_H
#define GAME_MOTION_SET_H

#include "game/ref.h"
#include "game/vec.h"

#define MOTION_SET_LOOP 0x1
#define MOTION_SET_DONE 0x2
#define MOTION_SET_FADE 0x4

typedef struct MotionSet {
    int flags;
    int count;
    REF(REF(void)) paks;
    REF(void) uvAnims;
    REF(void) model;
} MotionSet;

#endif
