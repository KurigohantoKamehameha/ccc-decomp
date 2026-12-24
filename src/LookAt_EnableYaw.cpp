#include "game/actor_motion.h"

extern "C" void LookAt_EnableYaw(ActorMotion* s){ s->flags &= ~0x2; }
