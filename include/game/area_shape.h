#ifndef GAME_AREA_SHAPE_H
#define GAME_AREA_SHAPE_H

#include "game/ref.h"
#include "game/vec.h"
#include "game/dlist.h"

struct DesignMarker;
struct FieldObj;

enum AreaShapeFlag {
    AREA_SHAPE_DISABLED = 1
};

typedef struct AreaShape {
    int flags;
    REF(struct DesignMarker) shape;
    REF(struct FieldObj) fieldObj;
    REF(void) owner;
    DListNode node;
} AreaShape;

typedef struct AreaShapeNode {
    REF(AreaShape) shape;
    REF(struct AreaShapeNode) next;
} AreaShapeNode;

#endif
