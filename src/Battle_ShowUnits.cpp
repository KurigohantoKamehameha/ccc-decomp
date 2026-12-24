extern "C" {

#include "game/battle.h"
extern void BattleUnit_Show(BattleUnit *, int, int, int);

void Battle_ShowUnits(Battle *battle, const unsigned char *values)
{
    int i;
    for (i = 0; i < 4; ++i) {
        BattleUnit *unit = Battle_UnitAt(battle->units, i);
        if (unit)
            BattleUnit_Show(unit, *(const unsigned char *)((unsigned int)values + i), 0, 0);
    }
}
}
