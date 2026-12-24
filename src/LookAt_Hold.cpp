#include "game/actor_motion.h"

extern "C" void LookAt_Hold(ActorMotion *motion)
{
    motion->held = 1;
}
