#include "game/battle.h"
#include "game/battle_funcs.h"

void Battle_StartCmdRollTimer(Battle *battle, int cmdRollFrames)
{
    battle->cmdRollFrame = 0;
    battle->cmdRollFrames = cmdRollFrames;
}
