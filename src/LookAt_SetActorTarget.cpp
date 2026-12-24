#include "game/actor_motion.h"
#include "game/look_at_funcs.h"

void LookAt_SetActorTarget(ActorMotion *motion, int mode)
{
    motion->mode = mode;
    motion->state = 2;
    motion->active = 1;
}
