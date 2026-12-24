#include "game/actor_funcs.h"

extern "C" {
extern char s_hiShape[];
void Model_ShowMesh(Model *, const char *, int);

void Actor_UpdateHiShape(Actor *actor, int shown)
{
    if (!actor->hiShapeShown)
        Model_ShowMesh(&actor->model, s_hiShape, (shown == 1) & 0xFF);
}
}
