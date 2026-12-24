#include "game/gauge.h"

extern "C" void Gauge_SetColor(Gauge *gauge, int color)
{
    gauge->color = color;
}
