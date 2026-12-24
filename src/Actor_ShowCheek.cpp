#include "game/actor_funcs.h"

extern "C" {
extern const char s_cheekShape[1];
void Model_ShowMesh(Model *model, const char *name, int show);
}

void Actor_ShowCheek(Actor *actor, int show)
{
    Model_ShowMesh(&actor->model, s_cheekShape, (show != 0) & 0xFF);
}
