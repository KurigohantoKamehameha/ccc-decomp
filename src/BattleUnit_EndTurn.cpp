#include "game/battle_unit_funcs.h"

void BattleUnit_EndTurn(BattleUnit *unit, int b, int c, int d)
{
    BattleUnit_ClearTurnEffects((Unit *)unit, b, c, d);
}
