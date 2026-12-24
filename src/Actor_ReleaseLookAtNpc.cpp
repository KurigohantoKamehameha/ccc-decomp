#include "game/actor.h"

extern "C" int LookAt_Release(void*);
extern "C" int func_08810A1C(void*);
extern "C" int Actor_ReleaseLookAtNpc(Actor *actor)
{
    LookAt_Release(((char *)&actor->motion));
    int result = func_08810A1C(((char *)&actor->motion));
    actor->resource.shapeMotion = 0;
    return result;
}
