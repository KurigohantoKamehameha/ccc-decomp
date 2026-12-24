#include "game/actor_funcs.h"
#include "game/model_funcs.h"

void Actor_ShowShape(Actor *actor, const char *name, int show)
{
    if (!name)
        return;
    Model_ShowMesh(&actor->model, name, (show != 0) & 0xFF);
}
