#include "game/actor_contributions.h"

extern "C" {
float BattleUnit_GetMagicDefenseMod(BattleUnit *actor)
{
    int first = SumContributions(actor, 3);
    int second = SumContributions(actor, 11);
    unsigned int third = SumContributions(actor, 7);
    return (float)(int)((unsigned int)first - second - third);
}
}
