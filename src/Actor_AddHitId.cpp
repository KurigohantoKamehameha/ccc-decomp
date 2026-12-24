#include "game/actor_funcs.h"

void Actor_AddHitId(Actor *actor, int v)
{
    actor->hitIds[actor->hitIdCount] = v;
    actor->hitIdCount++;
    if (actor->hitIdCount == 16)
        actor->hitIdCount = 0;
}
