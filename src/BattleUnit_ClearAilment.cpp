extern "C" {
#include "game/battle.h"
struct S { char p[0x14]; int side; char q[0x128]; int f140, f144, f148, f14C, f150; };
void BattleUnit_ClearAilment(S *s)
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
