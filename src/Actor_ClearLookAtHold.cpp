#include "game/actor_funcs.h"

extern "C" void LookAt_ClearHold(void *);

void Actor_ClearLookAtHold(Actor *actor)
{
    LookAt_ClearHold(&actor->motion);
}
