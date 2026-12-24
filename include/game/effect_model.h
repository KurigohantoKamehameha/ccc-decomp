#ifndef GAME_EFFECT_MODEL_H
#define GAME_EFFECT_MODEL_H

#include "game/vec.h"

typedef struct EffectModel {
    unsigned char visible;
    char pad1[0x3];
    void *model;
    void *motion;
    void *uvAnim;
    unsigned char isClone;
    char pad11[0x3];
} EffectModel;

#endif
