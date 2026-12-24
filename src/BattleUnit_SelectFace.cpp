#include "game/battle_unit.h"
#include "game/actor_funcs.h"

extern "C" int BattleUnit_CheckCond(BattleUnit *, int);

extern "C" int BattleUnit_SelectFace(BattleUnit *unit, int p1, int p2)
{
    if (unit == 0) {
        return 0;
    }
    if (p1 < 0) {
        return 0;
    }
    int result = BattleUnit_CheckCond(unit, p2);
    if (result == 0) {
        return 0;
    }
    Actor_SelectFace(unit->actor, p1);
    return 0;
}
