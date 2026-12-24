#include "game/actor_motion.h"
#include "game/look_at_funcs.h"

void LookAt_SetMode(ActorMotion *motion, int state)
{
    motion->state = state;
}
