extern "C" {

#include "game/battle.h"

extern void Battle_Update(Battle *);
extern void Battle_UpdateResume(Battle *);

void Battle_UpdateTask(Battle *battle)
{
    unsigned char ready = (battle->suspended || battle->resumeRequested) ? 0 : 1;
    if (ready)
        Battle_Update(battle);
    else
        Battle_UpdateResume(battle);
}
}
