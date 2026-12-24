#include "game/actor_motion.h"

extern "C" {
float Angle_AbsDiff(float p0, float p1);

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
