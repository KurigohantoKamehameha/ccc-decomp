#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"

extern "C" {
void BattleUnit_SetTurnTarget(BattleUnit *unit, int turnTarget, int arg2)
{
    int new_var;
    new_var = (arg2 & 0xFF) != 0;
    unit->turnTarget = turnTarget;
    unit->turnMode = (int)new_var;
}
}
