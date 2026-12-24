#ifndef GAME_LIGHT_BOX_H
#define GAME_LIGHT_BOX_H

#include "game/vec.h"

typedef struct LightBox {
    int type, color;
    char pad8[8];
    Vec3A lo, hi, position;
    float yaw;
} LightBox;

typedef struct LightBoxList {
    int count;
    char pad4[0xC];
    LightBox boxes[1];
} LightBoxList;

#endif
