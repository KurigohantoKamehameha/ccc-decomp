#include "game/actor_motion.h"

extern "C" void LookAt_ClearTurning(ActorMotion *motion)
{
    motion->flags &= ~8;
}
