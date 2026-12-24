#include "game/battle.h"
#include "game/battle_funcs.h"

int Battle_BeginPhase3(Battle *battle)
{
    int ret = 0;
    battle->phase = 3;
    return ret;
}
