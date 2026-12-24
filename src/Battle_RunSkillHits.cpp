#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"

extern "C" {
void Battle_RunSkillHits(Battle *battle)
{
    int i = 0;
    int valid = 1;
    BattleUnit **units = battle->units;
    do {
        BattleUnit *unit = (i < 0 || !valid) ? 0 : units[i];
        if (unit && BattleUnit_TakeSkillHit(unit))
            Battle_ApplySkillHit(battle, unit);
        ++i;
        valid = i < 4;
    } while (valid);
}
}
