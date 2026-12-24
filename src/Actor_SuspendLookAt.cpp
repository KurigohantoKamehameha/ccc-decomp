#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

void Actor_SuspendLookAt(Actor *actor)
{
    LookAt_Suspend(&actor->motion);
}
