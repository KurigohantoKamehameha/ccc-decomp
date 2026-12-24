#include "game/actor_motion.h"

extern "C" int LookTurn_IsDone(MotionAxis *axis)
{
    return ((axis->elapsed < axis->duration) ^ 1);
}
