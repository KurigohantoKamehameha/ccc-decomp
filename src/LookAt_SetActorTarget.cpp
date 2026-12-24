#include "game/actor_motion.h"

extern "C" void LookAt_SetActorTarget(ActorMotion* p0, int p1){ p0->mode = p1; p0->state = 0x2; p0->active = 0x1; }
