#ifndef GAME_TRAIL_H
#define GAME_TRAIL_H

#include "game/vec.h"

typedef struct Trail {
    void *segments;
    int count;
    float length;
    signed char flags;
    char padD[0x3];
    Vec3 axis;
} Trail;

#endif
