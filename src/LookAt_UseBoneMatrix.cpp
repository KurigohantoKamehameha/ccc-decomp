#include "game/actor_motion.h"

extern "C" void LookAt_UseBoneMatrix(ActorMotion *s)
{
    s->flags |= 0x40;
}
