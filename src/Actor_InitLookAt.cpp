#include "game/actor.h"

extern "C" void LookAt_Init(void *, void *, struct Actor *, int, float);
extern "C" void Actor_InitLookAt(struct Actor *actor)
{
    actor->model.shapeMotion = &actor->motion.vtable;
    LookAt_Init(&actor->motion.vtable, &actor->model.flags, actor, actor->id, 3.0f);
}
