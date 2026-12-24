#include "game/actor_motion.h"
#include "game/look_at_funcs.h"

void LookAt_DisableBody(ActorMotion *motion)
{
    motion->flags |= 0x20;
}
