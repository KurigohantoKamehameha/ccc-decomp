#include "game/actor_funcs.h"

template <class T> inline T Clamp(const T &v, const T &lo, const T &hi)
{
    return v >= lo ? (hi < v ? hi : v) : lo;
}

void Actor_SetSpeed(Actor *actor, float v)
{
    float r = Clamp<float>(v, 0.0f, 10.0f);
    actor->script.speed = (int)r;
    actor->model.speed = r * 2.0f;
}
