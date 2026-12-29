#include "game/battle_unit_funcs.h"
#include "game/vec_copy.h"

extern "C" void BattleUnit_PlayHitEffect(BattleUnit *unit)
{
    HitEffectParams hit;
    hit.sound = 0x5E;
    hit.bone = 0x22;
    hit.effect = 0x31F6029;
    BattleUnit_StartHitEffect(unit, hit);
}
