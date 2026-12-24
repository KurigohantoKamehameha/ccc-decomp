#include "game/actor.h"

extern "C" int Model_SetScale(void*);
extern "C" int Actor_SetScale(Actor *actor, float x0)
{
    actor->scale.x = x0;
    int result = Model_SetScale(((char *)&actor->resource));
    return result;
}
