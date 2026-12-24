#include "game/actor_motion.h"

extern "C" void LookAt_SetActorTarget(ActorMotion *motion, int mode)
{
    motion->mode = mode;
    motion->state = 2;
    motion->active = 1;
}
