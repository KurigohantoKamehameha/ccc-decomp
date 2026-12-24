#include "game/battle.h"
#include "game/battle_funcs.h"

int Battle_BeginVsPhase(Battle *battle)
{
    int ret = 1;
    battle->phase = 1;
    return ret;
}
