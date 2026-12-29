#include "game/battle_unit_funcs.h"
#include "game/vec_copy.h"

extern "C" void BattleUnit_ReactToHit(BattleUnit *unit)
{
    HitEffectParams hit;
    hit.sound = 0x5E;
    hit.bone = 7;
    hit.effect = 0x1007000;
    BattleUnit_StartHitEffect(unit, hit);
    BattleUnit_PlayActionVoice(unit, 6);
}
