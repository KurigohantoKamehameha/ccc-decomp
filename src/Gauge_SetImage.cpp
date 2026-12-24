#include "game/gauge.h"
struct S { char pad[0x24]; int v; };
extern "C" void Gauge_SetImage(Gauge *gauge, int image)
{
    gauge->image = image;
}
