#include "game/actor_motion.h"

extern "C" void LookAt_UseBoneMatrix(ActorMotion *actorMotion)
{
    actorMotion->flags |= 0x40;
}
