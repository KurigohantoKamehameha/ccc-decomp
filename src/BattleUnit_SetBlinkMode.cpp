#include "game/battle_unit.h"
#include "game/actor_funcs.h"

extern "C" int BattleUnit_CheckCond(BattleUnit *, int);

extern "C" int BattleUnit_SetBlinkMode(BattleUnit *unit, int hiMode, int p2)
{
    if (hiMode < 0) {
        return 0;
    }
    int result = BattleUnit_CheckCond(unit, p2);
    if (result == 0) {
        return 0;
    }
    Actor_SetBlinkMode(unit->actor, hiMode);
    return 0;
}
