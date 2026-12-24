#include "game/actor.h"

extern "C" int LookAt_Release(void*);
extern "C" int Actor_ReleaseLookAt(Actor *actor)
{
    int result = LookAt_Release(((char *)&actor->motion));
    actor->resource.shapeMotion = 0;
    return result;
}
