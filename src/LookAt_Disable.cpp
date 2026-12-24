#include "game/actor_motion.h"
#include "game/look_at_funcs.h"

void LookAt_Disable(ActorMotion *motion)
{
    motion->disabled = 1;
}
