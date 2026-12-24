#include "game/battle.h"

extern "C" void Battle_SetCmdRolling(Battle *battle, unsigned char x)
{
    battle->cmdRolling = x;
}
