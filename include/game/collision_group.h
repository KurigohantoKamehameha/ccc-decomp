#ifndef GAME_COLLISION_GROUP_H
#define GAME_COLLISION_GROUP_H

#include "game/dlist.h"

typedef struct CollisionGroup {
    char pad0[0x50];
    DListNode list;
} CollisionGroup;

#endif
