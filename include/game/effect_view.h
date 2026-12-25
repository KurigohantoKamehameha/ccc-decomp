#ifndef GAME_EFFECT_VIEW_H
#define GAME_EFFECT_VIEW_H

#include "game/vec.h"


typedef struct EffectView {
    Mat4 view;
    Mat4 rotation;
    Mat4 rotX;
    Mat4 rotY;
    int effect;
    char pad104[0xC];
    Mat4 inverse;
    Mat4 worldView;
    float distance;
    float depth;
    Vec3 corners[4];
    int counterA;
    int counterB;
    int counterC;
    char pad1D4[0xC];
} EffectView;

#endif
