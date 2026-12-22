struct S { float f0, f4, f8, fC; char p[0x1C]; int f2C; };
extern "C" {
float func_0890FAD4(float, float);
float func_0890FBC4(float);
float func_0890FB48(float, float);
void func_0880FA18(S *);
double fabs(double);
void func_0880FDB0(S *s, int dir, bool wrap, bool keep)
{
    s->f2C = dir;
    if (dir == 0) {
        if (s->f4 < 0) {
            s->f4 += 5.0f;
            if (s->f4 > 0)
                s->f4 = 0;
        } else {
            float d = func_0890FAD4(s->fC, s->f0);
            float lim = 60.0f;
            if (d > lim) {
                if (keep == 1)
                    func_0880FA18(s);
                else {
                    float t = func_0890FBC4(s->f0 + s->f4);
                    float r;
                    if (func_0890FB48(s->fC, t) < 5.0f)
                        r = lim;
                    else {
                        r = s->f4;
                        r += 5.0f;
                    }
                    s->f4 = r;
                }
            } else if (wrap) {
                s->f4 += 5.0f;
                float r = func_0890FB48(s->fC, s->f0);
                if (r < fabs(s->f4))
                    s->f4 = r;
            } else
                func_0880FA18(s);
        }
    } else if (dir == 1) {
        if (s->f4 > 0) {
            s->f4 -= 5.0f;
            if (s->f4 < 0)
                s->f4 = 0;
        } else {
            float d = func_0890FAD4(s->fC, s->f0);
            float lim = -60.0f;
            if (d < lim) {
                if (keep == 1)
                    func_0880FA18(s);
                else {
                    float t = func_0890FBC4(s->f0 + s->f4);
                    float r;
                    if (func_0890FB48(s->fC, t) < 5.0f)
                        r = lim;
                    else {
                        r = s->f4;
                        r -= 5.0f;
                    }
                    s->f4 = r;
                }
            } else if (wrap) {
                s->f4 -= 5.0f;
                float r = func_0890FB48(s->fC, s->f0);
                if (r < fabs(s->f4))
                    s->f4 = -r;
            } else
                func_0880FA18(s);
        }
    }
}
}
