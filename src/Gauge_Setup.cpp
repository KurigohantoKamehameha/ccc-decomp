#include "game/vec.h"
#include "game/gauge.h"
extern "C" void Gauge_SetImage(Gauge *, int);
extern "C" void Gauge_SetRate(Gauge *, float);
extern "C" void Gauge_SetPos(Gauge *, void *);

extern "C" void Gauge_Setup(Gauge *gauge, const Vec2W *v, Vec2A *src, int a, int layer, int priority, float f)
{
    Gauge_SetImage(gauge, a);
    Gauge_SetRate(gauge, f);
    Gauge_SetPos(gauge, src);
    (*(Vec2W *)&gauge->width) = *v;
    gauge->layer = layer;
    gauge->priority = priority;
}
