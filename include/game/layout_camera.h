#ifndef GAME_LAYOUT_CAMERA_H
#define GAME_LAYOUT_CAMERA_H

#include "game/vec.h"

typedef struct LayoutCamera {
    float scale;
    char pad4[0xC];
    Vec2A pos;
} LayoutCamera;

#endif
