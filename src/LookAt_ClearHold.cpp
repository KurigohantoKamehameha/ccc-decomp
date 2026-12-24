#include "game/actor_motion.h"

extern "C" void LookAt_ClearHold(ActorMotion* s){ s->flags &= ~0x4; }
