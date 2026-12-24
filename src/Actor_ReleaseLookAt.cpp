#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

void Actor_ReleaseLookAt(Actor *actor)
{
    LookAt_Release(&actor->motion);
    actor->model.shapeMotion = 0;
}
