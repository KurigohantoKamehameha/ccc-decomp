#include "game/battle.h"

extern "C" void Battle_IncChain(Battle *battle)
{
    battle->chain = (battle->chain + 1);
}
