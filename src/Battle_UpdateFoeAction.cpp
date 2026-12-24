#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"

extern "C" {
int Battle_UpdateFoeAction(Battle *battle)
{
    BattleUnit **units = battle->units;
    int r = 0;
    if (BattleUnit_IsActionDone(units[1])) {
        r = 1;
        Battle_Finish((int)battle);
        battle->outcome = 1;
    }
    return r;
}
}
