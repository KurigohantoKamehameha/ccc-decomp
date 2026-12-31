#ifndef GAME_EFFECT_MODEL_H
#define GAME_EFFECT_MODEL_H

#include "game/ref.h"
#include "game/model.h"
#include "game/vec.h"

typedef struct EffectModelData {
    Model model;
    Vec4 v230;
    Mat4 rotation;
    Vec3 scale;
    int size;
} EffectModelData;

typedef struct EffectModel {
    unsigned char visible;
    char pad1[0x3];
    REF(void) model;
    REF(void) motion;
    REF(void) uvAnim;
    unsigned char isClone;
    char pad11[0x3];
} EffectModel;

#endif
