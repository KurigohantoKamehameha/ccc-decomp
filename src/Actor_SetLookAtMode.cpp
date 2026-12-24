#include "game/actor_funcs.h"

extern "C" {
void LookAt_SetMode(ActorMotion *motion, int mode);
}

void Actor_SetLookAtMode(Actor *actor, int mode)
{
    LookAt_SetMode(&actor->motion, mode);
}
