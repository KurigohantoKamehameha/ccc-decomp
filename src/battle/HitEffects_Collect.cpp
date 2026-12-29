#include "game/battle_unit_funcs.h"
#include "game/hit_effects_funcs.h"

struct S1 {
    int source;
    char pad4[0x4];
    int mode;
    int hpDrainCount;
    char pad10[0x10];
    int mpDrainCount;
    char pad24[0x10];
    int stunCount;
    char pad38[0x10];
    int effect15Count;
    char pad4C[0x10];
    int chargeCount;
    char pad60[0x10];
    int effect17Count;
    char pad74[0x10];
    int effect34Count;
};

int HitEffects_Collect(HitEffects *effects)
{
    effects->hpDrain.count =
        BattleUnit_GetEffects(effects->source, effects->hpDrain.turns, effects->hpDrain.values, effects->slot, 0xC);
    effects->mpDrain.count =
        BattleUnit_GetEffects(effects->source, effects->mpDrain.turns, effects->mpDrain.values, effects->slot, 0xD);
    effects->stun.count =
        BattleUnit_GetEffects(effects->source, effects->stun.turns, effects->stun.values, effects->slot, 0xE);
    effects->effect15.count =
        BattleUnit_GetEffects(effects->source, effects->effect15.turns, effects->effect15.values, effects->slot, 0xF);
    effects->charge.count =
        BattleUnit_GetEffects(effects->source, effects->charge.turns, effects->charge.values, effects->slot, 0x10);
    effects->effect17.count =
        BattleUnit_GetEffects(effects->source, effects->effect17.turns, effects->effect17.values, effects->slot, 0x11);
    effects->effect34.count =
        BattleUnit_GetEffects(effects->source, effects->effect34.turns, effects->effect34.values, effects->slot, 0x22);
    return effects->effect34.count;
}
