extern "C" {
#include "game/battle.h"
#include "game/battle_funcs.h"

void Battle_UpdateTask(Battle *battle)
{
    unsigned char ready = (battle->suspended || battle->resumeRequested) ? 0 : 1;
    if (ready)
        Battle_Update(battle);
    else
        Battle_UpdateResume(battle);
}
}
