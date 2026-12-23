#ifndef GAME_MOTION_DATA_H
#define GAME_MOTION_DATA_H

#include "game/vec.h"

typedef struct MotionData {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    float length;
} MotionData;

#endif
