#include "game/actor_motion.h"

extern "C" {
float Angle_Diff(float, float);
float Angle_Wrap360(float);
float Angle_AbsDiff(float, float);
void LookTurn_Return(MotionAxis *);
double fabs(double);
void LookTurn_StepPitch(MotionAxis *s, int dir, bool wrap, bool keep)
{
    s->pitchDir = dir;
    if (dir == 0) {
        if (s->current < 0) {
            s->current += 5.0f;
            if (s->current > 0)
                s->current = 0;
        } else {
            float d = Angle_Diff(s->goal, s->origin);
            float lim = 60.0f;
            if (d > lim) {
                if (keep == 1)
                    LookTurn_Return(s);
                else {
                    float t = Angle_Wrap360(s->origin + s->current);
                    float r;
                    if (Angle_AbsDiff(s->goal, t) < 5.0f)
                        r = lim;
                    else {
                        r = s->current;
                        r += 5.0f;
                    }
                    s->current = r;
                }
            } else if (wrap) {
                s->current += 5.0f;
                float r = Angle_AbsDiff(s->goal, s->origin);
                if (r < fabs(s->current))
                    s->current = r;
            } else
                LookTurn_Return(s);
        }
    } else if (dir == 1) {
        if (s->current > 0) {
            s->current -= 5.0f;
            if (s->current < 0)
                s->current = 0;
        } else {
            float d = Angle_Diff(s->goal, s->origin);
            float lim = -60.0f;
            if (d < lim) {
                if (keep == 1)
                    LookTurn_Return(s);
                else {
                    float t = Angle_Wrap360(s->origin + s->current);
                    float r;
                    if (Angle_AbsDiff(s->goal, t) < 5.0f)
                        r = lim;
                    else {
                        r = s->current;
                        r -= 5.0f;
                    }
                    s->current = r;
                }
            } else if (wrap) {
                s->current -= 5.0f;
                float r = Angle_AbsDiff(s->goal, s->origin);
                if (r < fabs(s->current))
                    s->current = -r;
            } else
                LookTurn_Return(s);
        }
    }
}
}
