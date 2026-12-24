#include "game/battle_unit.h"

extern "C" int BattleUnit_CheckCond(BattleUnit*, int);
extern "C" int Actor_SetBlinkMode(int, int);
extern "C" int BattleUnit_SetBlinkMode(BattleUnit *unit, int p1, int p2)
{
    if (p1 < 0) {
        return 0;
    }
    int result = BattleUnit_CheckCond(unit, p2);
    if (result == 0) {
        return 0;
    }
    Actor_SetBlinkMode(((int)unit->actor), p1);
    return 0;
}
