#include "game/battle.h"

extern "C" void Battle_OnResume(Battle *battle)
{
    if (battle->resumeRequested != 0) {
        return;
    }
    battle->resumeRequested = 1;
}
