#include "game/actor_motion.h"
#include "game/look_at_funcs.h"

void LookAt_ClearPendingFlag1(ActorMotion *actorMotion)
{
    actorMotion->pendingFlags &= ~1;
}
