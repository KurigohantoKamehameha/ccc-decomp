#include "game/actor_motion.h"
#include "game/look_at_funcs.h"

void LookAt_Hold(ActorMotion *motion)
{
    motion->held = 1;
}
