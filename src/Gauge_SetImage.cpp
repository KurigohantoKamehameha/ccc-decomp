#include "game/gauge.h"

extern "C" void Gauge_SetImage(Gauge *gauge, int image)
{
    gauge->image = image;
}
