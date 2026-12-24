#include "game/actor_funcs.h"

extern "C" void LookAt_SyncToPose(void *);

void Actor_SyncLookAt(Actor *actor)
{
    LookAt_SyncToPose(&actor->motion);
}
