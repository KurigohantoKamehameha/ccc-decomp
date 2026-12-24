#include "game/actor_motion.h"

extern "C" void LookAt_SetHold(ActorMotion* s){ s->flags |= 0x4; }
