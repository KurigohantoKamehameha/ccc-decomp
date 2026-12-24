#include "game/actor.h"

extern "C" int LookAt_Release(void*);
extern "C" int LookAt_ClearPendingFlag1(void*);
extern "C" int Actor_ReleaseLookAtNpc(Actor *actor)
{
    LookAt_Release(((char *)&actor->motion));
    int result = LookAt_ClearPendingFlag1(((char *)&actor->motion));
    actor->resource.shapeMotion = 0;
    return result;
}
