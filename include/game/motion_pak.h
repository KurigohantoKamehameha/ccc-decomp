#ifndef GAME_MOTION_PAK_H
#define GAME_MOTION_PAK_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct MotionPak {
    REF(void) file;
    REF(struct Motion) motions;
    int count;
    int refCount;
} MotionPak;

#endif
