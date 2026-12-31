#ifndef GAME_MOTION_H
#define GAME_MOTION_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct Motion {
    REF(void) data;
    int id;
} Motion;

typedef struct MotionKeys {
    int keys;
    int count;
} MotionKeys;

#endif
