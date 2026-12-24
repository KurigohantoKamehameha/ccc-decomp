#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"

int Battle_GetUnitActionForCmd(Battle *battle, int i, int command, int variant)
{
    BattleUnit *u = Battle_UnitAt(battle->units, i);
    int r = BattleUnit_GetActionForCmd(u, command, variant);
    u->actionAtk = BattleUnit_GetAtkForAction(u, r);
    return r;
}
