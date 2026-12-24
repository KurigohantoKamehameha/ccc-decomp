#include "game/actor_motion.h"

extern "C" void LookAt_EnableBody(ActorMotion* s){ s->flags &= ~0x20; }
