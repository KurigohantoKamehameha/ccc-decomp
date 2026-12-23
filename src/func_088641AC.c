#include "game/actor_contributions.h"

float func_088641AC(BattleUnit *actor)
{
    int first = SumContributions(actor, 3);
    int second = SumContributions(actor, 10);
    unsigned int third = SumContributions(actor, 7);
    return (float)(int)((unsigned int)second + first - third);
}
