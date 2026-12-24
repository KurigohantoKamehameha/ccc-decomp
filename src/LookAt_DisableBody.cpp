#include "game/actor_motion.h"

extern "C" void LookAt_DisableBody(ActorMotion *motion)
{
    motion->flags |= 0x20;
}
