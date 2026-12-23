#include "game/battle_skills.h"

extern "C" void BattleUnit_ApplyHpMpLoss(BattleUnit *unit, int hp, int mp)
{
    if (HasEffect((Effects *)unit->effects, 24)) {
        hp = 0;
        mp = 0;
    }
    Chara_AddHp(unit->actor, (int)(0u - hp));
    Chara_AddMp(unit->actor, (int)(0u - mp));
}
