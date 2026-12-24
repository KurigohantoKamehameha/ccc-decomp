#include "game/actor.h"

extern "C" void Actor_SetMotionBlend(Actor *actor, float blend)
{
    actor->model.blendStep = blend;
    actor->stateFlags = (actor->stateFlags | 0x20000000);
}
