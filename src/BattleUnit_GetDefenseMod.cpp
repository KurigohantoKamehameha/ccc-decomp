#include "game/actor_contributions.h"

extern "C" {
float BattleUnit_GetDefenseMod(BattleUnit *actor)
{
    unsigned int base = SumContributions(actor, 2);
    unsigned int reduction = SumContributions(actor, 6);
    int extra25 = SumContributions(actor, 25);
    int extra28 = SumContributions(actor, 28);
    unsigned int extra32 = SumContributions(actor, 32);
    return (float)(int)((base - reduction) - ((unsigned int)extra28 + extra25 + extra32));
}
}
