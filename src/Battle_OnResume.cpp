#include "game/battle.h"
#include "game/battle_funcs.h"

void Battle_OnResume(Battle *battle)
{
    if (battle->resumeRequested != 0) {
        return;
    }
    battle->resumeRequested = 1;
}
