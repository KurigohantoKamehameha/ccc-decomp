#include "game/battle.h"

extern "C" int Battle_BeginVsPhase(Battle *battle)
{
    int ret = 1;
    battle->phase = 1;
    return ret;
}
