#include "game/battle_unit.h"

extern "C" int BattleUnit_CheckCond(BattleUnit*, int);
extern "C" int Actor_SetBlinkMode(int, int);
extern "C" int BattleUnit_SetBlinkMode(BattleUnit *unit, int hiMode, int p2)
{
    if (hiMode < 0) {
        return 0;
    }
    int result = BattleUnit_CheckCond(unit, p2);
    if (result == 0) {
        return 0;
    }
    Actor_SetBlinkMode(((int)unit->actor), hiMode);
    return 0;
}
