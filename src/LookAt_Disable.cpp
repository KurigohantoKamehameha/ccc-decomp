#include "game/actor_motion.h"

extern "C" void LookAt_Disable(ActorMotion *motion)
{
    motion->disabled = 1;
}
