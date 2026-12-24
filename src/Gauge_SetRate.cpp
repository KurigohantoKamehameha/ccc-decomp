#include "game/gauge.h"

template<class T> inline T Clamp(const T &v, const T &lo, const T &hi) { return v >= lo ? (hi < v ? hi : v) : lo; }

extern "C" void Gauge_SetRate(Gauge *s, float v)
{
    s->rate = Clamp<float>(v, 0.0f, 1.0f);
}
