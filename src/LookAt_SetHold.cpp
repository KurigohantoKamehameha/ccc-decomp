#include "game/actor_motion.h"

extern "C" void LookAt_SetHold(ActorMotion *motion)
{
    motion->flags |= 4;
}
