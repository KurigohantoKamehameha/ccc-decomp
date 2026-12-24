#include "game/actor_funcs.h"

void Actor_SetMotionBlend(Actor *actor, float blend)
{
    actor->model.blendStep = blend;
    actor->stateFlags = (actor->stateFlags | ACTOR_STATE_CUSTOM_BLEND);
}
