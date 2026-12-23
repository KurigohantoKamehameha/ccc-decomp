#include "game/vec.h"

struct S { char p[0x10]; Vec2W v; char q[8]; int f28, f2C; };
extern "C" void func_08878E3C(S *, int);
extern "C" void Gauge_SetRate(S *, float);
extern "C" void Gauge_SetPos(S *, void *);
extern "C" void Gauge_Setup(S *s, const Vec2W *v, void *src, int a, int b, int c, float f)
{
    func_08878E3C(s, a);
    Gauge_SetRate(s, f);
    Gauge_SetPos(s, src);
    s->v = *v;
    s->f28 = b;
    s->f2C = c;
}
