#include "game/battle.h"
extern "C" int BattleUnit_GetActionForCmd(BattleUnit *, int, int);
extern "C" int BattleUnit_GetAtkForAction(BattleUnit *, int);
extern "C" int Battle_GetUnitActionForCmd(Battle *battle, int i, int command, int variant)
{
    BattleUnit *u = Battle_UnitAt(battle->units, i);
    int r = BattleUnit_GetActionForCmd(u, command, variant);
    *(int *)((char *)u + 0x1124) = BattleUnit_GetAtkForAction(u, r);
    return r;
}
