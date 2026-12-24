#include "game/actor_motion.h"

extern "C" void LookAt_ClearTurning(ActorMotion* s){ s->f238 &= ~0x8; }
