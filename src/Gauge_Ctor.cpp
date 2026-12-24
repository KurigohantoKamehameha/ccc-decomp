#include "game/gauge.h"
#include "game/gauge_funcs.h"

Gauge *Gauge_Ctor(Gauge *gauge)
{
    gauge->x = 0.0f;
    gauge->y = 0.0f;
    gauge->width = 1.0f;
    gauge->height = 1.0f;
    gauge->rate = 1.0f;
    gauge->image = -1;
    gauge->layer = 0;
    gauge->priority = 0;
    gauge->color = -1;
    return gauge;
}
