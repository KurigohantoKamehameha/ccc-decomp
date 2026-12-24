#include "game/battle.h"

extern "C" unsigned char Battle_IsCmdRolling(Battle *battle)
{
    return battle->cmdRolling;
}
