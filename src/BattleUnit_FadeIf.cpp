#include "game/battle_unit_funcs.h"

int BattleUnit_FadeIf(BattleUnit *unit, int p1, int p2, int p3)
{
    int result = BattleUnit_CheckCond(unit, p3);
    if (result == 0) {
        return 0;
    }
    BattleUnit_StartFade(unit, ((p2 != 0) & 0xFF), p1);
    return 0;
}
