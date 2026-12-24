#ifndef GAME_LOOK_POSE_H
#define GAME_LOOK_POSE_H

#include "game/vec.h"

typedef struct LookPose {
    Mat4 current[3];
    Mat4 base[3];
    int id;
    unsigned char active;
    char pad185[0xB];
} LookPose;

#endif
