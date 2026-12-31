#ifndef GAME_EFFECT_LIST_H
#define GAME_EFFECT_LIST_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct EffectList {
    REF(struct Effect) effects;
    int count;
    int used;
} EffectList;

#endif
