#include "game/actor_motion.h"

extern "C" MotionAxis* LookTurn_Ctor(MotionAxis* p0){ p0->duration = 0; p0->origin = 0.0f; p0->current = 0.0f; p0->f8 = 0.0f; p0->goal = 0.0f; p0->elapsed = 0; p0->start = 0.0f; p0->target = 0.0f; p0->base = 0.0f; p0->mode = 0; p0->yawDir = -1; p0->pitchDir = -1; return p0; }
