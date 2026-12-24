#include "game/battle.h"

extern "C" int Battle_BeginPhase7(Battle *battle)
{
    battle->phase = 7;
    return 1;
}
