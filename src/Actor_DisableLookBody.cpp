#include "game/actor_funcs.h"

extern "C" void LookAt_DisableBody(void *);

void Actor_DisableLookBody(Actor *actor)
{
    LookAt_DisableBody(&actor->motion);
}
