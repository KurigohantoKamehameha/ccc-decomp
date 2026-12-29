#include "game/battle_unit_funcs.h"

extern "C" void BattleUnit_TickEffects(BattleUnit *unit, bool side)
{
    BattleUnit_TickAilment(unit, side);
    BattleUnit_TickSeals(unit, side);
    BattleUnit_TickStun(unit, side);
    BattleUnit_TickBuffs(unit, side);
}
