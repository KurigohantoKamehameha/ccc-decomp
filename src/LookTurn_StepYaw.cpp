#include "game/actor_motion.h"

extern "C" {
float Angle_Diff(float, float);
float Angle_Wrap360(float);
float Angle_AbsDiff(float, float);
void LookTurn_Return(MotionAxis *);
double fabs(double);
void LookTurn_StepYaw(MotionAxis *o, int mode, unsigned char b, unsigned char c)
{
    o->yawDir = mode;
    if (mode == 0) {
        if (o->current < 0.0f) {
            o->current += 5.0f;
        } else if (!(Angle_Diff(o->goal, o->origin) <= 60.0f)) {
            if (c == 1)
                LookTurn_Return(o);
            else {
                float t = Angle_Wrap360(o->origin + o->current);
                o->current = Angle_AbsDiff(o->goal, t) < 5.0f ? 60.0f : o->current + 5.0f;
            }
        } else if (b) {
            o->current += 5.0f;
            float d = Angle_AbsDiff(o->goal, o->origin);
            if (d < fabs(o->current))
                o->current = d <= 0.0f ? -d : d;
        } else
            LookTurn_Return(o);
    } else if (mode == 1) {
        if (!(o->current <= 0.0f)) {
            o->current -= 5.0f;
        } else if (Angle_Diff(o->goal, o->origin) < -60.0f) {
            if (c == 1)
                LookTurn_Return(o);
            else {
                float t = Angle_Wrap360(o->origin + o->current);
                o->current = Angle_AbsDiff(o->goal, t) < 5.0f ? -60.0f : o->current - 5.0f;
            }
        } else if (b) {
            o->current -= 5.0f;
            float d = Angle_AbsDiff(o->goal, o->origin);
            if (d < fabs(o->current))
                o->current = d < 0.0f ? d : -d;
        } else
            LookTurn_Return(o);
    }
    if (!(o->current <= 60.0f))
        o->current = 60.0f;
    else if (o->current < -60.0f)
        o->current = -60.0f;
}
}
