#include "game/actor_funcs.h"

extern "C" {
extern const char s_glassShape[1];
void Model_ShowMesh(Model *model, const char *name, int show);
}

void Actor_ShowGlasses(Actor *actor, int show)
{
    Model_ShowMesh(&actor->model, s_glassShape, (show != 0) & 0xFF);
}
