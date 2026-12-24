#include "game/actor_funcs.h"

extern "C" void LookAt_SetHold(void *);

void Actor_SetLookAtHold(Actor *actor)
{
    LookAt_SetHold(&actor->motion);
}
