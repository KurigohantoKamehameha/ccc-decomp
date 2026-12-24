#include "game/actor_funcs.h"

extern "C" void LookAt_Reset(void *);

void Actor_ResetLookAt(Actor *actor)
{
    LookAt_Reset(&actor->motion);
}
