#include "game/battle.h"

extern "C" void Battle_SetCmdRolling(Battle *battle, unsigned char cmdRolling)
{
    battle->cmdRolling = cmdRolling;
}
