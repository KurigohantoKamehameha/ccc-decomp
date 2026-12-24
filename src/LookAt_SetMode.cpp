#include "game/actor_motion.h"

extern "C" void LookAt_SetMode(ActorMotion *motion, int x)
{
    motion->state = x;
}
