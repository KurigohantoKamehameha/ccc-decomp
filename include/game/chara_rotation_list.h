#ifndef GAME_CHARA_ROTATION_LIST_H
#define GAME_CHARA_ROTATION_LIST_H

#include "game/ref.h"

typedef struct CharaRotation {
    int id;
    float x, y, z;
    float speed;
    float angle;
} CharaRotation;

typedef struct CharaRotationList {
    REF(void) vtable;
    REF(CharaRotation) entries;
    int count;
    unsigned char active;
} CharaRotationList;

#endif
