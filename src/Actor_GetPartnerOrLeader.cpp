#include "game/actor_funcs.h"

Actor *Actor_GetPartnerOrLeader(Actor *actor)
{
    if (actor->leader)
        return actor->leader;
    if (actor->partner)
        return actor->partner;
    return 0;
}
