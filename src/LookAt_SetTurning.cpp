#include "game/actor_motion.h"

extern "C" void LookAt_SetTurning(ActorMotion *motion)
{
    motion->flags |= 8;
}
