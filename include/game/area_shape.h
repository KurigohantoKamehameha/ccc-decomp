#ifndef GAME_AREA_SHAPE_H
#define GAME_AREA_SHAPE_H

#include "game/vec.h"

typedef struct AreaShape {
    int f0;
    void *f4;
    int f8;
    void *owner;
} AreaShape;

typedef struct AreaShapeNode {
    AreaShape *shape;
    struct AreaShapeNode *next;
} AreaShapeNode;

#endif
