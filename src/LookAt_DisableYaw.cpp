#include "game/actor_motion.h"
#include "game/look_at_funcs.h"

void LookAt_DisableYaw(ActorMotion *motion)
{
    motion->flags |= 2;
}
