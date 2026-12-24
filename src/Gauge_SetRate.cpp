#include "game/gauge.h"
#include "game/gauge_funcs.h"

template <class T> inline T Clamp(const T &v, const T &lo, const T &hi)
{
    return v >= lo ? (hi < v ? hi : v) : lo;
}

void Gauge_SetRate(Gauge *gauge, float v)
{
    gauge->rate = Clamp<float>(v, 0.0f, 1.0f);
}
