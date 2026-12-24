#include "game/actor_motion.h"

extern "C" void LookAt_DisablePitch(ActorMotion *motion)
{
    motion->flags |= 1;
}
