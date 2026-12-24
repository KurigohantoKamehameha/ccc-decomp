#include "game/actor.h"

extern "C" void Actor_AddHitId(struct Actor *actor, int v)
{
    actor->hitIds[actor->hitIdCount] = v;
    actor->hitIdCount++;
    if (actor->hitIdCount == 16) actor->hitIdCount = 0;
}
