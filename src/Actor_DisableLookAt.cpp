#include "game/actor_funcs.h"

extern "C" void LookAt_Disable(void *);

void Actor_DisableLookAt(Actor *actor)
{
    LookAt_Disable(&actor->motion);
}
