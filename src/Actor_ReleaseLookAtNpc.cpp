#include "game/actor_funcs.h"

extern "C" {
void LookAt_Release(ActorMotion *motion);
void LookAt_ClearPendingFlag1(ActorMotion *motion);
}

void Actor_ReleaseLookAtNpc(Actor *actor)
{
    LookAt_Release(&actor->motion);
    LookAt_ClearPendingFlag1(&actor->motion);
    actor->model.shapeMotion = 0;
}
