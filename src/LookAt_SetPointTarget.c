#include "game/vec.h"
#include "game/actor_motion.h"
void LookAt_SetPointTarget(ActorMotion *o, Vec3W *v)
{
    (*(Vec3W *)&o->targetPoint) = *v;
    o->state = 1;
    o->active = 1;
}
