#include "game/battle.h"

extern "C" void Battle_SetChain(Battle *battle, int x)
{
    battle->chain = x;
}
