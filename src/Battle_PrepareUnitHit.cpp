#include "game/battle.h"
extern "C" void BattleUnit_PrepareHit(BattleUnit *, int, int, int, int);

extern "C" void Battle_PrepareUnitHit(Battle *battle, int index, int slot, int kind)
{
    BattleUnit *unit = Battle_UnitAt(battle->units, index);
    BattleUnit_PrepareHit(unit, (battle->unitFlags[index] & 0x10) != 0, (unit->condFlags & 0x80) != 0, slot, kind);
}
