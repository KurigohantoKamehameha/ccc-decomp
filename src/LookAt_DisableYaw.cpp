#include "game/actor_motion.h"

extern "C" void LookAt_DisableYaw(ActorMotion* s){ s->flags |= 0x2; }
