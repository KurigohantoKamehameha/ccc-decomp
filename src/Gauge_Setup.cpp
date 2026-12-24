#include "game/vec.h"
#include "game/gauge.h"
#include "game/gauge_funcs.h"

void Gauge_Setup(Gauge *gauge, const Vec2W *v, Vec2A *src, int a, int layer, int priority, float f)
{
    Gauge_SetImage(gauge, a);
    Gauge_SetRate(gauge, f);
    Gauge_SetPos(gauge, (const Pos2W *)src);
    (*(Vec2W *)&gauge->width) = *v;
    gauge->layer = layer;
    gauge->priority = priority;
}
