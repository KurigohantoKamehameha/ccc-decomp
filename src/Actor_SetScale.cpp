#include "game/actor_funcs.h"

extern "C" {
void Model_SetScale(Model *model, float scale);
}

void Actor_SetScale(Actor *actor, float scale)
{
    actor->scale.x = scale;
    Model_SetScale(&actor->model, scale);
}
