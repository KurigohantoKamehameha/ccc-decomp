#include "game/actor_funcs.h"

extern "C" {
extern char s_hiShape[];
void Model_ShowMesh(Model *, const char *, int);

void Actor_SetHiShape(Actor *actor, int shown)
{
    actor->hiShapeShown = shown == 1;
    if (actor->hiShapeShown)
        Model_ShowMesh(&actor->model, s_hiShape, 0);
}
}
