#ifndef GAME_COLLISION_GROUP_H
#define GAME_COLLISION_GROUP_H

#include "game/vec.h"

typedef struct CollisionGroup {
    char pad0[0x50];
    void *data;
    struct DListNode *first;
    struct DListNode *last;
} CollisionGroup;

#endif
