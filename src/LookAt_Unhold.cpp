#include "game/actor_motion.h"

extern "C" void LookAt_Unhold(ActorMotion *motion)
{
    motion->held = 0;
}
