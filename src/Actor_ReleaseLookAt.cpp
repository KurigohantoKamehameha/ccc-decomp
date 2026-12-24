#include "game/actor_funcs.h"

extern "C" {
void LookAt_Release(ActorMotion *motion);
}

void Actor_ReleaseLookAt(Actor *actor)
{
    LookAt_Release(&actor->motion);
    actor->model.shapeMotion = 0;
}
