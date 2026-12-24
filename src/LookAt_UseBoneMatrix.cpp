#include "game/actor_motion.h"
#include "game/look_at_funcs.h"

void LookAt_UseBoneMatrix(ActorMotion *actorMotion)
{
    actorMotion->flags |= 0x40;
}
