#include "game/actor_funcs.h"

extern "C" void LookAt_DisablePitch(void *);

void Actor_DisableLookPitch(Actor *actor)
{
    LookAt_DisablePitch(&actor->motion);
}
