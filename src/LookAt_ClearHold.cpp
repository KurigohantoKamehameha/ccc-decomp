#include "game/actor_motion.h"

extern "C" void LookAt_ClearHold(ActorMotion *motion)
{
    motion->flags &= ~4;
}
