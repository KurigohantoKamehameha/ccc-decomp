#include "game/actor_funcs.h"

extern "C" void LookAt_DisableYaw(void *);

void Actor_DisableLookYaw(Actor *actor)
{
    LookAt_DisableYaw(&actor->motion);
}
