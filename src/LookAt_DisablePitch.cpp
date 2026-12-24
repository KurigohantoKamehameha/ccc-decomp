#include "game/actor_motion.h"

extern "C" void LookAt_DisablePitch(ActorMotion* s){ s->flags |= 0x1; }
