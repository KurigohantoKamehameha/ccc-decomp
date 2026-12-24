#include "game/battle.h"

extern "C" void Battle_Draw(Battle *);
extern "C" void Battle_EndResume(Battle *);

extern "C" void Battle_DrawTask(Battle *battle)
{
    if (battle->suspended == 0 && battle->resumeRequested == 0) {
        Battle_Draw(battle);
        return;
    }
    Battle_EndResume(battle);
}
