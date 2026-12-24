#include "game/battle.h"

extern "C" void Battle_SetChain(Battle *battle, int chain)
{
    battle->chain = chain;
}
