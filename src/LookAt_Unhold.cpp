#include "game/actor_motion.h"

extern "C" void LookAt_Unhold(ActorMotion* s){ s->held = 0; }
