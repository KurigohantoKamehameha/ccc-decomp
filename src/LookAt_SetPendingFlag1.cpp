#include "game/actor_motion.h"

extern "C" void LookAt_SetPendingFlag1(ActorMotion *s)
{
    s->pendingFlags |= 1;
}
