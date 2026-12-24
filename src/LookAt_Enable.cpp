#include "game/actor_motion.h"

extern "C" void LookAt_Enable(ActorMotion *motion)
{
    motion->disabled = 0;
}
