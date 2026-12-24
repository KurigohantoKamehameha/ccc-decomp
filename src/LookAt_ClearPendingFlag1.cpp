#include "game/actor_motion.h"
struct S { char pad[0x280]; unsigned int v; };
extern "C" void LookAt_ClearPendingFlag1(ActorMotion *s)
{
    s->pendingFlags &= ~1;
}
