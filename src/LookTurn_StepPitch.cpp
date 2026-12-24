#include "game/actor_motion.h"

extern "C" {
float Angle_Diff(float, float);
float Angle_Wrap360(float);
float Angle_AbsDiff(float, float);
void LookTurn_Return(MotionAxis *);
double fabs(double);

void LookTurn_StepPitch(MotionAxis *axis, int dir, bool wrap, bool keep)
{
    axis->pitchDir = dir;
    if (dir == 0) {
        if (axis->current < 0) {
            axis->current += 5.0f;
            if (axis->current > 0)
                axis->current = 0;
        } else {
            float d = Angle_Diff(axis->goal, axis->origin);
            float lim = 60.0f;
            if (d > lim) {
                if (keep == 1)
                    LookTurn_Return(axis);
                else {
                    float t = Angle_Wrap360(axis->origin + axis->current);
                    float r;
                    if (Angle_AbsDiff(axis->goal, t) < 5.0f)
                        r = lim;
                    else {
                        r = axis->current;
                        r += 5.0f;
                    }
                    axis->current = r;
                }
            } else if (wrap) {
                axis->current += 5.0f;
                float r = Angle_AbsDiff(axis->goal, axis->origin);
                if (r < fabs(axis->current))
                    axis->current = r;
            } else
                LookTurn_Return(axis);
        }
    } else if (dir == 1) {
        if (axis->current > 0) {
            axis->current -= 5.0f;
            if (axis->current < 0)
                axis->current = 0;
        } else {
            float d = Angle_Diff(axis->goal, axis->origin);
            float lim = -60.0f;
            if (d < lim) {
                if (keep == 1)
                    LookTurn_Return(axis);
                else {
                    float t = Angle_Wrap360(axis->origin + axis->current);
                    float r;
                    if (Angle_AbsDiff(axis->goal, t) < 5.0f)
                        r = lim;
                    else {
                        r = axis->current;
                        r -= 5.0f;
                    }
                    axis->current = r;
                }
            } else if (wrap) {
                axis->current -= 5.0f;
                float r = Angle_AbsDiff(axis->goal, axis->origin);
                if (r < fabs(axis->current))
                    axis->current = -r;
            } else
                LookTurn_Return(axis);
        }
    }
}
}
