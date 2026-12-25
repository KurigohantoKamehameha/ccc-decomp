#include "game/actor_funcs.h"

extern "C" void LookAt_Init(void *, void *, struct Actor *, int, float);

void Actor_InitLookAt(Actor *actor)
{
    actor->model.shapeMotion = &actor->motion.vtable;
    LookAt_Init(&actor->motion.vtable, &actor->model.flags, actor, actor->id, 3.0f);
}
