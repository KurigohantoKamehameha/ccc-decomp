#include "game/battle.h"
int func_08865804(BattleUnit *);
void func_0883F5A0(Battle *, BattleUnit *);
void func_0883E3B0(Battle *battle)
{
    int i = 0;
    int valid = 1;
    BattleUnit **units = battle->units;
    do {
        BattleUnit *unit = (i < 0 || !valid) ? 0 : units[i];
        if (unit && func_08865804(unit))
            func_0883F5A0(battle, unit);
        ++i;
        valid = i < 4;
    } while (valid);
}
