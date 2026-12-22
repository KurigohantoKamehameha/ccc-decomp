struct O { float f0, f4, f8, fC; char p[0x18]; int mode; };
extern "C" {
float func_0890FAD4(float, float);
float func_0890FBC4(float);
float func_0890FB48(float, float);
void func_0880FA18(O *);
double fabs(double);
void func_0880FA84(O *o, int mode, unsigned char b, unsigned char c)
{
    o->mode = mode;
    if (mode == 0) {
        if (o->f4 < 0.0f) {
            o->f4 += 5.0f;
        } else if (!(func_0890FAD4(o->fC, o->f0) <= 60.0f)) {
            if (c == 1)
                func_0880FA18(o);
            else {
                float t = func_0890FBC4(o->f0 + o->f4);
                o->f4 = func_0890FB48(o->fC, t) < 5.0f ? 60.0f : o->f4 + 5.0f;
            }
        } else if (b) {
            o->f4 += 5.0f;
            float d = func_0890FB48(o->fC, o->f0);
            if (d < fabs(o->f4))
                o->f4 = d <= 0.0f ? -d : d;
        } else
            func_0880FA18(o);
    } else if (mode == 1) {
        if (!(o->f4 <= 0.0f)) {
            o->f4 -= 5.0f;
        } else if (func_0890FAD4(o->fC, o->f0) < -60.0f) {
            if (c == 1)
                func_0880FA18(o);
            else {
                float t = func_0890FBC4(o->f0 + o->f4);
                o->f4 = func_0890FB48(o->fC, t) < 5.0f ? -60.0f : o->f4 - 5.0f;
            }
        } else if (b) {
            o->f4 -= 5.0f;
            float d = func_0890FB48(o->fC, o->f0);
            if (d < fabs(o->f4))
                o->f4 = d < 0.0f ? d : -d;
        } else
            func_0880FA18(o);
    }
    if (!(o->f4 <= 60.0f))
        o->f4 = 60.0f;
    else if (o->f4 < -60.0f)
        o->f4 = -60.0f;
}
}
