#ifndef GAME_EFFECT_MODEL_H
#define GAME_EFFECT_MODEL_H

#include "game/vec.h"

typedef struct EffectModel {
    int visible;
    void *model;
    void *uvAnim;
    void *motion;
    unsigned char f10;
    char pad11[0x3];
} EffectModel;

#endif
