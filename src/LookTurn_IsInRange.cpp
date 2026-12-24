#include "game/actor_motion.h"
#include "game/angle_funcs.h"
#include "game/look_turn_funcs.h"

extern "C" {
unsigned int LookTurn_IsInRange(MotionAxis *axis)
{
    float fVar1;

    fVar1 = Angle_AbsDiff(axis->goal, axis->origin);
    if (60.0 < fVar1) {
        return 0;
    }
    return 1;
}
}
