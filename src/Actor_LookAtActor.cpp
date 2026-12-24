#include "game/actor.h"

extern "C" int LookAt_SetActorTarget(void *, int);
extern "C" int Actor_LookAtActor(Actor *actor, int p1, int p2)
{
    int result = LookAt_SetActorTarget(((char *)&actor->motion), p2);
    return result;
}
