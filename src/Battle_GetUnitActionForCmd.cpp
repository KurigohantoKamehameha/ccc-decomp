#include "game/battle.h"
extern "C" int BattleUnit_GetActionForCmd(BattleUnit *, int, int);
extern "C" int BattleUnit_GetAtkForAction(BattleUnit *, int);
extern "C" int Battle_GetUnitActionForCmd(Battle *b, int i, int x, int y)
{
    BattleUnit *u = Battle_UnitAt(b->units, i);
    int r = BattleUnit_GetActionForCmd(u, x, y);
    *(int *)((char *)u + 0x1124) = BattleUnit_GetAtkForAction(u, r);
    return r;
}
