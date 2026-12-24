#include "game/actor.h"

extern "C" int LookAt_Release(void*);
extern "C" int LookAt_ClearPendingFlag1(void*);
extern "C" int Actor_ReleaseLookAtNpc(Actor *actor)
{
    LookAt_Release(&actor->motion);
    int result = LookAt_ClearPendingFlag1(&actor->motion);
    actor->model.shapeMotion = 0;
    return result;
}
