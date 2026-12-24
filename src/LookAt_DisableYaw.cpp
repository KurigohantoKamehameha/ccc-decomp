#include "game/actor_motion.h"

extern "C" void LookAt_DisableYaw(ActorMotion *motion)
{
    motion->flags |= 2;
}
