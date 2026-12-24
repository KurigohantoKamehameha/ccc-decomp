#include "game/actor.h"

extern "C" void Actor_SetMotionBlend(Actor *actor, float blend)
{
    actor->resource.blend = blend;
    actor->stateFlags = (actor->stateFlags | 0x20000000);
}
