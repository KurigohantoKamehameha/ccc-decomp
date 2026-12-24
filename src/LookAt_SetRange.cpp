#include "game/actor_motion.h"

extern "C" void LookAt_SetRange(ActorMotion *motion, float x0)
{
    motion->rangeSq = (x0 * x0);
}
