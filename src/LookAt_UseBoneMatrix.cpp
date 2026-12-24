#include "game/actor_motion.h"
struct S { char pad[0x238]; unsigned int v; };
extern "C" void LookAt_UseBoneMatrix(ActorMotion *s)
{
    s->flags |= 0x40;
}
