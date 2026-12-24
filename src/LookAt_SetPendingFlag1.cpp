#include "game/actor_motion.h"

extern "C" void LookAt_SetPendingFlag1(ActorMotion *actorMotion)
{
    actorMotion->pendingFlags |= 1;
}
