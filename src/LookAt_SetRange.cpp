#include "game/actor_motion.h"
#include "game/look_at_funcs.h"

void LookAt_SetRange(ActorMotion *motion, float x0)
{
    motion->rangeSq = (x0 * x0);
}
