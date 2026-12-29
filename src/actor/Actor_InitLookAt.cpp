#include "game/actor_funcs.h"

extern "C" void LookAt_Init(void *, float, void *, struct Actor *, int);

void Actor_InitLookAt(Actor *actor)
{
    actor->model.shapeMotion = &actor->motion.vtable;
    LookAt_Init(&actor->motion.vtable, 3.0f, &actor->model.flags, actor, actor->id);
}
