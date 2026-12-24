#include "game/vec.h"
#include "game/gauge.h"
extern "C" void Gauge_SetImage(Gauge *, int);
extern "C" void Gauge_SetRate(Gauge *, float);
extern "C" void Gauge_SetPos(Gauge *, void *);
extern "C" void Gauge_Setup(Gauge *s, const Vec2W *v, void *src, int a, int b, int c, float f)
{
    Gauge_SetImage(s, a);
    Gauge_SetRate(s, f);
    Gauge_SetPos(s, src);
    (*(Vec2W *)&s->width) = *v;
    s->layer = b;
    s->priority = c;
}
