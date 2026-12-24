#ifndef GAME_AREA_SHAPE_H
#define GAME_AREA_SHAPE_H

#include "game/vec.h"
#include "game/dlist.h"

struct FieldObj;

typedef struct AreaShape {
    int flags;
    void *shape;
    struct FieldObj *fieldObj;
    void *owner;
    DListNode node;
} AreaShape;

typedef struct AreaShapeNode {
    AreaShape *shape;
    struct AreaShapeNode *next;
} AreaShapeNode;

#endif
