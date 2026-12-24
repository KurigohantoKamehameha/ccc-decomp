#include "game/actor_motion.h"
#include "game/look_at_funcs.h"

void LookAt_Unhold(ActorMotion *motion)
{
    motion->held = 0;
}
