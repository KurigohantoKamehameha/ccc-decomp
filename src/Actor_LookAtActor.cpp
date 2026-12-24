#include "game/actor.h"

extern "C" int LookAt_SetActorTarget(void *, int);
extern "C" int Actor_LookAtActor(Actor *actor, int p1, int mode)
{
    int result = LookAt_SetActorTarget(((char *)&actor->motion), mode);
    return result;
}
