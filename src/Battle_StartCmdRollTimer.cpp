#include "game/battle.h"

extern "C" void Battle_StartCmdRollTimer(Battle *battle, int cmdRollFrames)
{
    battle->cmdRollFrame = 0;
    battle->cmdRollFrames = cmdRollFrames;
}
