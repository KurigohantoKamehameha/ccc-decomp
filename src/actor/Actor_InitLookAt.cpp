#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

void Actor_InitLookAt(Actor *actor)
{
    actor->model.shapeMotion = &actor->motion;
    LookAt_Init(&actor->motion, 3.0f, &actor->model, actor, actor->id);
}
