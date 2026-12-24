#include "game/actor_motion.h"

extern "C" void LookAt_EnableBody(ActorMotion* s){ s->f238 &= ~0x20; }
