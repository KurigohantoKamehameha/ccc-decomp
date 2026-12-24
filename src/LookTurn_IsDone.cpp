#include "game/actor_motion.h"
#include "game/look_turn_funcs.h"

int LookTurn_IsDone(MotionAxis *axis)
{
    return ((axis->elapsed < axis->duration) ^ 1);
}
