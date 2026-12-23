#ifndef GAME_MOTION_SET_H
#define GAME_MOTION_SET_H

#include "game/vec.h"

typedef struct MotionSet {
    int flags;
    int count;
    void **paks;
    void *uvAnims;
    void *model;
} MotionSet;

#endif
