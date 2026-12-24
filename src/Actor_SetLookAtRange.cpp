#include "game/actor_funcs.h"

extern "C" {
void LookAt_SetRange(ActorMotion *motion, float range);
}

void Actor_SetLookAtRange(Actor *actor, float range)
{
    LookAt_SetRange(&actor->motion, range);
}
