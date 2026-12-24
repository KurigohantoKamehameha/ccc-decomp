#include "game/actor_funcs.h"
#include "game/model_funcs.h"

void Actor_SetScale(Actor *actor, float scale)
{
    actor->scale.x = scale;
    Model_SetScale(&actor->model, scale);
}
