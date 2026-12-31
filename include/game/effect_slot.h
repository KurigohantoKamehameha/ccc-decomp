#ifndef GAME_EFFECT_SLOT_H
#define GAME_EFFECT_SLOT_H

#include "game/ref.h"
#include "game/effect.h"

#ifdef __cplusplus
struct EffectSlot {
    int isEventEffect;
    REF(Effect) effect;
    float time;
    int f0C;
    EffectSlot() : isEventEffect(-1), effect(0), time(-1.0f), f0C(-1) {}
};
#else
typedef struct EffectSlot {
    int isEventEffect;
    Effect *effect;
    float time;
    int f0C;
} EffectSlot;
#endif

#endif
