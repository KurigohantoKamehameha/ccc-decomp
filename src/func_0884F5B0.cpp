#include "game/battle.h"
extern "C" void func_08864F68(BattleUnit *, int, int, int, int);
extern "C" void func_0884F5B0(Battle *battle, int index, int x, int y)
{
    BattleUnit *unit = Battle_UnitAt(battle->units, index);
    func_08864F68(unit, (*(int *)((char *)battle + index * 4 + 0x330) & 0x10) != 0, (*(int *)((char *)unit + 0x1140) & 0x80) != 0, x, y);
}
