#include "game/actor_motion.h"

extern "C" void LookAt_DisableBody(ActorMotion* s){ s->flags |= 0x20; }
