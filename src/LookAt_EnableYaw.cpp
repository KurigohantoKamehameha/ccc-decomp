#include "game/actor_motion.h"

extern "C" void LookAt_EnableYaw(ActorMotion* s){ s->f238 &= ~0x2; }
