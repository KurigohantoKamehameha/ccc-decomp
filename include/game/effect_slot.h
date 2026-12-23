#ifndef GAME_EFFECT_SLOT_H
#define GAME_EFFECT_SLOT_H

#include "game/effect.h"

struct EffectSlot {
    int id;
    Effect *effect;
    float time;
    int f0C;
    EffectSlot() : id(-1), effect(0), time(-1.0f), f0C(-1) {}
};

#endif
