#include "game/actor_motion.h"

extern "C" {
float Angle_Diff(float, float);
float Angle_Wrap360(float);
float Angle_AbsDiff(float, float);
void LookTurn_Return(MotionAxis *);
double fabs(double);

void LookTurn_StepYaw(MotionAxis *axis, int mode, unsigned char b, unsigned char c)
{
    axis->yawDir = mode;
    if (mode == 0) {
        if (axis->current < 0.0f) {
            axis->current += 5.0f;
        } else if (!(Angle_Diff(axis->goal, axis->origin) <= 60.0f)) {
            if (c == 1)
                LookTurn_Return(axis);
            else {
                float t = Angle_Wrap360(axis->origin + axis->current);
                axis->current = Angle_AbsDiff(axis->goal, t) < 5.0f ? 60.0f : axis->current + 5.0f;
            }
        } else if (b) {
            axis->current += 5.0f;
            float d = Angle_AbsDiff(axis->goal, axis->origin);
            if (d < fabs(axis->current))
                axis->current = d <= 0.0f ? -d : d;
        } else
            LookTurn_Return(axis);
    } else if (mode == 1) {
        if (!(axis->current <= 0.0f)) {
            axis->current -= 5.0f;
        } else if (Angle_Diff(axis->goal, axis->origin) < -60.0f) {
            if (c == 1)
                LookTurn_Return(axis);
            else {
                float t = Angle_Wrap360(axis->origin + axis->current);
                axis->current = Angle_AbsDiff(axis->goal, t) < 5.0f ? -60.0f : axis->current - 5.0f;
            }
        } else if (b) {
            axis->current -= 5.0f;
            float d = Angle_AbsDiff(axis->goal, axis->origin);
            if (d < fabs(axis->current))
                axis->current = d < 0.0f ? d : -d;
        } else
            LookTurn_Return(axis);
    }
    if (!(axis->current <= 60.0f))
        axis->current = 60.0f;
    else if (axis->current < -60.0f)
        axis->current = -60.0f;
}
}
