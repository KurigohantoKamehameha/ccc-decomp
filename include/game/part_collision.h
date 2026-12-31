#ifndef GAME_PART_COLLISION_H
#define GAME_PART_COLLISION_H

#include "game/ref.h"

struct FieldObj;

typedef struct PartCollision {
    REF(struct FieldObj) owner;
    REF(void) data;
    REF(void) collision;
} PartCollision;

#endif
