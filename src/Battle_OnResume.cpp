#include "game/battle.h"

extern "C" void Battle_OnResume(Battle *battle)
{
    if (battle->f430 != 0) {
        return;
    }
    battle->f430 = 1;
}
