#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

void Actor_ReleaseLookAtNpc(Actor *actor)
{
    LookAt_Release(&actor->motion);
    LookAt_ClearPendingFlag1(&actor->motion);
    actor->model.shapeMotion = 0;
}
