#include "game/battle.h"

extern "C" int Battle_BeginPhase3(Battle *battle)
{
    int ret = 0;
    battle->phase = 3;
    return ret;
}
