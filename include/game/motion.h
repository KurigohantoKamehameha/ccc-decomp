#ifndef GAME_MOTION_H
#define GAME_MOTION_H

#include "game/vec.h"

typedef struct Motion {
    void *data;
    int id;
} Motion;

typedef struct MotionKeys {
    int keys;
    int count;
} MotionKeys;

#endif
