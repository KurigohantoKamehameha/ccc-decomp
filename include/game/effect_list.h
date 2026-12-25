#ifndef GAME_EFFECT_LIST_H
#define GAME_EFFECT_LIST_H

#include "game/vec.h"

typedef struct EffectList {
    struct Effect *effects;
    int count;
    int used;
} EffectList;

#endif
