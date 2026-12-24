extern "C" {
#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_ClearAilment(BattleUnit *unit)
{
    unit->ailmentValue = 0;
    unit->ailmentTurns = 0;
    unit->ailmentKind = 0;
    unit->ailmentFlags = 0;
    unit->ailmentStacks = 1;
    if (unit->side == 0 || unit->side == 1) {
        Battle *battle = Battle_Get();
        if (battle) {
            int n = unit->side;
            for (int i = 0; i < 6; i++)
                battle->side[n].prevSkillUsed[i - 0x8B] = 0;
            if (unit->side == 0)
                battle->extraSkillFlags = 0;
        }
    }
}
}
