#include "game/actor_motion.h"

extern "C" void LookAt_EnableYaw(ActorMotion *motion)
{
    motion->flags &= ~2;
}
