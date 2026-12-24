#ifndef GAME_EFFECT_VIEW_H
#define GAME_EFFECT_VIEW_H

#include "game/vec.h"


typedef struct EffectView {
    Mat4 view;
    Mat4 rotation;
    char pad80[0x110];
    float distance;
    float depth;
    Vec3 corners[4];
    char pad1C8[0x8];
} EffectView;

#endif
