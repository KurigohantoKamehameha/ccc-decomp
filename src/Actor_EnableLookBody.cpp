#include "game/actor_funcs.h"

extern "C" void LookAt_EnableBody(void *);

void Actor_EnableLookBody(Actor *actor)
{
    LookAt_EnableBody(&actor->motion);
}
