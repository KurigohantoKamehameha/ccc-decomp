#include "game/actor_motion.h"

extern "C" void LookAt_ClearPendingFlag1(ActorMotion *s)
{
    s->pendingFlags &= ~1;
}
