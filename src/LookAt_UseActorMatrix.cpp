#include "game/actor_motion.h"

extern "C" void LookAt_UseActorMatrix(ActorMotion *s)
{
    s->flags &= ~0x40;
}
