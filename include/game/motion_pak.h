#ifndef GAME_MOTION_PAK_H
#define GAME_MOTION_PAK_H

#include "game/vec.h"

typedef struct MotionPak {
    void *file;
    struct Motion *motions;
    int count;
    int refCount;
} MotionPak;

#endif
