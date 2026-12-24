#include "game/actor_funcs.h"

extern "C" void LookAt_Suspend(void *);

void Actor_SuspendLookAt(Actor *actor)
{
    LookAt_Suspend(&actor->motion);
}
