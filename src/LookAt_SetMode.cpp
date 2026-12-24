#include "game/actor_motion.h"

extern "C" void LookAt_SetMode(ActorMotion* s, int x){ s->state = x; }
