#ifndef GAME_FIELD_OBJ_LIST_H
#define GAME_FIELD_OBJ_LIST_H

#include "game/ref.h"
#include "game/vec.h"

#include "game/field_obj.h"

typedef struct FieldObjNode {
    REF(FieldObj) obj;
    REF(struct FieldObjNode) next;
} FieldObjNode;

typedef struct FieldObjList {
    char pad0[0x230];
    FieldObjNode head;
} FieldObjList;

#endif
