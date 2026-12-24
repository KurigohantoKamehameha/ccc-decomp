#include "game/actor_funcs.h"

extern "C" {
void Model_ShowMesh(Model *model, const char *name, int show);
}

void Actor_ShowShape(Actor *actor, const char *name, int show)
{
    if (!name)
        return;
    Model_ShowMesh(&actor->model, name, (show != 0) & 0xFF);
}
