#include "game/actor_funcs.h"

extern "C" void LookAt_EnableYaw(void *);

void Actor_EnableLookYaw(Actor *actor)
{
    LookAt_EnableYaw(&actor->motion);
}
