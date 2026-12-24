#include "game/actor_motion.h"
#include "game/look_at_funcs.h"

void LookAt_DisablePitch(ActorMotion *motion)
{
    motion->flags |= 1;
}
