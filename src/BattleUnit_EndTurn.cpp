#include "game/battle_unit_funcs.h"

void BattleUnit_EndTurn(BattleUnit *unit)
{
    BattleUnit_ClearTurnEffects((Unit *)unit);
}
