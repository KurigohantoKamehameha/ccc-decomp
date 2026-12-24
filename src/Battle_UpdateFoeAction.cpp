#include "game/battle.h"

extern "C" {
int BattleUnit_IsActionDone(BattleUnit *);
void Battle_Finish(Battle *);

int Battle_UpdateFoeAction(Battle *battle)
{
    BattleUnit **units = battle->units;
    int r = 0;
    if (BattleUnit_IsActionDone(units[1])) {
        r = 1;
        Battle_Finish(battle);
        battle->outcome = 1;
    }
    return r;
}
}
