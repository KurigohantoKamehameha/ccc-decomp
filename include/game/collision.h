#ifndef GAME_COLLISION_H
#define GAME_COLLISION_H

#include "game/vec.h"

typedef struct Collision {
    void *data;
    unsigned int flags;
    char pad8[0x4];
    void *useGrid;
    Mat4 matrix;
    char pad50[0x10];
} Collision;

#endif
