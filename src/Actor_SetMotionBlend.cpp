#include "game/actor.h"

extern "C" void Actor_SetMotionBlend(Actor *actor, float x0)
{
    actor->resource.blend = x0;
    actor->stateFlags = (actor->stateFlags | 0x20000000);
}
