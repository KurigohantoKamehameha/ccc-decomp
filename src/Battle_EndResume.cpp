#include "game/battle.h"

extern "C" void Battle_EndResume(Battle *battle)
{
    if (battle->resuming == 0) {
        return;
    }
    battle->f42C = 0;
    battle->f430 = 0;
    battle->resuming = 0;
}
