#include "game/actor_motion.h"

extern "C" void LookAt_ClearTurning(ActorMotion* s){ s->flags &= ~0x8; }
