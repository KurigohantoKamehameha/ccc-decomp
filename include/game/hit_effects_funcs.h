#ifndef GAME_HIT_EFFECTS_FUNCS_H
#define GAME_HIT_EFFECTS_FUNCS_H

#include "game/battle_unit.h"

typedef struct HitEffectTotal {
    int count;
    int turns[2];
    int values[2];
} HitEffectTotal;

typedef struct HitEffects {
    BattleUnit *source;
    BattleUnit *target;
    int slot;
    HitEffectTotal hpDrain;
    HitEffectTotal mpDrain;
    HitEffectTotal stun;
    HitEffectTotal effect15;
    HitEffectTotal charge;
    HitEffectTotal effect17;
    HitEffectTotal effect34;
} HitEffects;

#ifdef __cplusplus
extern "C" {
#endif
int HitEffects_Collect(HitEffects *effects);
#ifdef __cplusplus
}
#endif

#endif
