extern "C" {
struct S { char p[0x10]; float f10, f14, f18, f1C, f20, f24; int f28, f2C; char q[0xC]; unsigned char f3C, f3D; };
float func_08988D40(float);
void ScrollBar_SetLayer(S *, int);
void ScrollBar_SetPriority(S *, int);
void ScrollBar_SetupEx(S *s, float a, float b, int c, int d, float t, int e, int f)
{
    s->f24 = 0;
    s->f10 = a;
    s->f14 = b;
    s->f28 = c;
    s->f2C = d;
    s->f3C = 1;
    s->f3D = 1;
    float from = a, to = b;
    if (!((int)from < (int)to) || t <= 0.0001f) {
        s->f14 = from;
        to = from;
        s->f3C = 0;
    }
    if (to != 0)
        s->f1C = from / to;
    s->f20 = func_08988D40(from - 2.0f - from * s->f1C + 0.5f);
    if (s->f20 < 0.0001f)
        s->f20 = 0;
    if (!(t <= 0)) {
        float v = s->f20 / t;
        s->f18 = v + v / t;
    } else
        s->f18 = 0;
    ScrollBar_SetLayer(s, e);
    ScrollBar_SetPriority(s, f);
}
}
