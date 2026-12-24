#include "game/actor.h"

template<class T> inline T Clamp(const T &v, const T &lo, const T &hi) { return v >= lo ? (hi < v ? hi : v) : lo; }

extern "C" void Actor_SetSpeed(Actor *actor, float v)
{
    float r = Clamp<float>(v, 0.0f, 10.0f);
    actor->script.speed = (int)r;
    actor->resource.motionRate = r * 2.0f;
}
