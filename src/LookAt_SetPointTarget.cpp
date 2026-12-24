#include "game/vec.h"
#include "game/actor_motion.h"
#include "game/look_at_funcs.h"

extern "C" {
void LookAt_SetPointTarget(ActorMotion *motion, Vec3W *v)
{
    (*(Vec3W *)&motion->targetPoint) = *v;
    motion->state = 1;
    motion->active = 1;
}
}
