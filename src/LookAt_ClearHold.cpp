#include "game/actor_motion.h"

extern "C" void LookAt_ClearHold(ActorMotion* s){ s->f238 &= ~0x4; }
