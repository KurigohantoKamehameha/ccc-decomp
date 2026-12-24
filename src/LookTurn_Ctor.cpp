#include "game/actor_motion.h"
#include "game/look_turn_funcs.h"

MotionAxis *LookTurn_Ctor(MotionAxis *axis)
{
    axis->duration = 0;
    axis->origin = 0.0f;
    axis->current = 0.0f;
    axis->f8 = 0.0f;
    axis->goal = 0.0f;
    axis->elapsed = 0;
    axis->start = 0.0f;
    axis->target = 0.0f;
    axis->base = 0.0f;
    axis->mode = 0;
    axis->yawDir = -1;
    axis->pitchDir = -1;
    return axis;
}
