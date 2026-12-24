#include "game/battle.h"
#include "game/battle_funcs.h"

void Battle_EndResume(Battle *battle)
{
    if (battle->resuming == 0) {
        return;
    }
    battle->suspended = 0;
    battle->resumeRequested = 0;
    battle->resuming = 0;
}
