#include "game/actor_motion.h"
struct S { char pad[0x238]; unsigned int v; };
extern "C" void LookAt_UseActorMatrix(ActorMotion *s)
{
    s->flags &= ~0x40;
}
