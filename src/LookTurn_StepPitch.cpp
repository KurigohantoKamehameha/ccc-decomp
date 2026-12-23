struct S { float f0, f4, f8, fC; char p[0x1C]; int f2C; };
extern "C" {
float Angle_Diff(float, float);
float Angle_Wrap360(float);
float Angle_AbsDiff(float, float);
void LookTurn_Return(S *);
double fabs(double);
void LookTurn_StepPitch(S *s, int dir, bool wrap, bool keep)
{
    s->f2C = dir;
    if (dir == 0) {
        if (s->f4 < 0) {
            s->f4 += 5.0f;
            if (s->f4 > 0)
                s->f4 = 0;
        } else {
            float d = Angle_Diff(s->fC, s->f0);
            float lim = 60.0f;
            if (d > lim) {
                if (keep == 1)
                    LookTurn_Return(s);
                else {
                    float t = Angle_Wrap360(s->f0 + s->f4);
                    float r;
                    if (Angle_AbsDiff(s->fC, t) < 5.0f)
                        r = lim;
                    else {
                        r = s->f4;
                        r += 5.0f;
                    }
                    s->f4 = r;
                }
            } else if (wrap) {
                s->f4 += 5.0f;
                float r = Angle_AbsDiff(s->fC, s->f0);
                if (r < fabs(s->f4))
                    s->f4 = r;
            } else
                LookTurn_Return(s);
        }
    } else if (dir == 1) {
        if (s->f4 > 0) {
            s->f4 -= 5.0f;
            if (s->f4 < 0)
                s->f4 = 0;
        } else {
            float d = Angle_Diff(s->fC, s->f0);
            float lim = -60.0f;
            if (d < lim) {
                if (keep == 1)
                    LookTurn_Return(s);
                else {
                    float t = Angle_Wrap360(s->f0 + s->f4);
                    float r;
                    if (Angle_AbsDiff(s->fC, t) < 5.0f)
                        r = lim;
                    else {
                        r = s->f4;
                        r -= 5.0f;
                    }
                    s->f4 = r;
                }
            } else if (wrap) {
                s->f4 -= 5.0f;
                float r = Angle_AbsDiff(s->fC, s->f0);
                if (r < fabs(s->f4))
                    s->f4 = -r;
            } else
                LookTurn_Return(s);
        }
    }
}
}
