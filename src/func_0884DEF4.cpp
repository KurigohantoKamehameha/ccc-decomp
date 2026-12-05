extern "C" {

#include "game/battle.h"
extern void func_088673F8(BattleUnit *, int, int, int);
void func_0884DEF4(Battle *battle, const unsigned char *values)
{
    int i;
    for (i = 0; i < 4; ++i) {
        BattleUnit *unit = Battle_UnitAt(battle->units, i);
        if (unit) func_088673F8(unit, *(const unsigned char *)((unsigned int)values + i), 0, 0);
    }
}

}
