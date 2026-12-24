#include "game/battle_unit_funcs.h"

int BattleUnit_DeleteEffectIf(BattleUnit *unit, int p1, int p2)
{
    int result = BattleUnit_CheckCond(unit, p2);
    if (result == 0) {
        return result;
    }
    BattleUnit_DeleteEffectById(unit, p1);
    return result;
}
