#include "game/actor_funcs.h"
#include "game/model_funcs.h"

extern "C" {
extern char s_hiShape[];

void Actor_SetHiShape(Actor *actor, int shown)
{
    actor->hiShapeShown = shown == 1;
    if (actor->hiShapeShown)
        Model_ShowMesh(&actor->model, s_hiShape, 0);
}
}
