#include "game/actor.h"

extern "C" int Actor_GetPartnerOrLeader(Actor *actor)
{
    if (actor->leader != 0) {
        return (int)actor->leader;
    }
    if (actor->partner != 0) {
        return (int)actor->partner;
    }
    return 0;
}
