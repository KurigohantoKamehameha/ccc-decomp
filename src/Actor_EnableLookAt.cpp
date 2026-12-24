#include "game/actor_funcs.h"

extern "C" void LookAt_Enable(void *);

void Actor_EnableLookAt(Actor *actor)
{
    LookAt_Enable(&actor->motion);
}
