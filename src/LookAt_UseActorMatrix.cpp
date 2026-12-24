#include "game/actor_motion.h"

extern "C" void LookAt_UseActorMatrix(ActorMotion *actorMotion)
{
    actorMotion->flags &= ~0x40;
}
