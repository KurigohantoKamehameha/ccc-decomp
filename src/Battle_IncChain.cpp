#include "game/battle.h"
#include "game/battle_funcs.h"

void Battle_IncChain(Battle *battle)
{
    battle->chain = (battle->chain + 1);
}
