extern "C" {
#include "game/battle.h"
#include "game/battle_unit.h"
void BattleUnit_ClearAilment(BattleUnit *s)
{
    s->f14C = 0;
    s->f148 = 0;
    s->f144 = 0;
    s->f140 = 0;
    s->f150 = 1;
    if (s->side == 0 || s->side == 1) {
        Battle *battle = Battle_Get();
        if (battle) {
            int n = s->side;
            for (int i = 0; i < 6; i++)
                battle->side[n].fC7[i - 0x8B] = 0;
            if (s->side == 0)
                battle->f448 = 0;
        }
    }
}
}
