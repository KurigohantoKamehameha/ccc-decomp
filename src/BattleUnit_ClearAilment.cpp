extern "C" {
#include "game/battle.h"
#include "game/battle_unit.h"
void BattleUnit_ClearAilment(BattleUnit *s)
{
    s->ailmentValue = 0;
    s->ailmentTurns = 0;
    s->ailmentKind = 0;
    s->ailmentFlags = 0;
    s->ailmentStacks = 1;
    if (s->side == 0 || s->side == 1) {
        Battle *battle = Battle_Get();
        if (battle) {
            int n = s->side;
            for (int i = 0; i < 6; i++)
                battle->side[n].prevSkillUsed[i - 0x8B] = 0;
            if (s->side == 0)
                battle->extraSkillFlags = 0;
        }
    }
}
}
