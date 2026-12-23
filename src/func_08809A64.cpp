#include "game/actor.h"

template<class T> inline T Clamp(const T &v, const T &lo, const T &hi) { return v >= lo ? (hi < v ? hi : v) : lo; }

extern "C" void func_08809A64(Actor *s, float v)
{
    float r = Clamp<float>(v, 0.0f, 10.0f);
    s->script.stackSize = (int)r;
    s->resource.f110 = r * 2.0f;
}
