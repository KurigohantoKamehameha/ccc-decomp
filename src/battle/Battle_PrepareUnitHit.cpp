#include "game/battle_unit_funcs.h"
#include "game/battle.h"
#include "game/battle_funcs.h"

void Battle_PrepareUnitHit(Battle *battle, int index, int slot, int kind)
{
    BattleUnit *unit = Battle_UnitAt(battle->units, index);
    int special = (battle->unitFlags[index] & 0x10) != 0;
    bool guarding = (unit->condFlags & 0x80) != 0;
    BattleUnit_PrepareHit(unit, special, guarding, slot, kind);
}
