struct O { float f0, f4, f8, fC; char p[0x18]; int mode; };
extern "C" {
float Angle_Diff(float, float);
float Angle_Wrap360(float);
float Angle_AbsDiff(float, float);
void LookTurn_Return(O *);
double fabs(double);
void LookTurn_StepYaw(O *o, int mode, unsigned char b, unsigned char c)
{
    o->mode = mode;
    if (mode == 0) {
        if (o->f4 < 0.0f) {
            o->f4 += 5.0f;
        } else if (!(Angle_Diff(o->fC, o->f0) <= 60.0f)) {
            if (c == 1)
                LookTurn_Return(o);
            else {
                float t = Angle_Wrap360(o->f0 + o->f4);
                o->f4 = Angle_AbsDiff(o->fC, t) < 5.0f ? 60.0f : o->f4 + 5.0f;
            }
        } else if (b) {
            o->f4 += 5.0f;
            float d = Angle_AbsDiff(o->fC, o->f0);
            if (d < fabs(o->f4))
                o->f4 = d <= 0.0f ? -d : d;
        } else
            LookTurn_Return(o);
    } else if (mode == 1) {
        if (!(o->f4 <= 0.0f)) {
            o->f4 -= 5.0f;
        } else if (Angle_Diff(o->fC, o->f0) < -60.0f) {
            if (c == 1)
                LookTurn_Return(o);
            else {
                float t = Angle_Wrap360(o->f0 + o->f4);
                o->f4 = Angle_AbsDiff(o->fC, t) < 5.0f ? -60.0f : o->f4 - 5.0f;
            }
        } else if (b) {
            o->f4 -= 5.0f;
            float d = Angle_AbsDiff(o->fC, o->f0);
            if (d < fabs(o->f4))
                o->f4 = d < 0.0f ? d : -d;
        } else
            LookTurn_Return(o);
    }
    if (!(o->f4 <= 60.0f))
        o->f4 = 60.0f;
    else if (o->f4 < -60.0f)
        o->f4 = -60.0f;
}
}
