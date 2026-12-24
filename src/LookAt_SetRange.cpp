#include "game/actor_motion.h"

extern "C" void LookAt_SetRange(ActorMotion* p0, float x0){ p0->rangeSq = (x0 * x0); }
