#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

void Actor_SyncLookAt(Actor *actor)
{
    LookAt_SyncToPose(&actor->motion);
}
