#include "game/funcs.h"
#include "game/actor.h"
Actor;

extern "C" char s_hiShape[];
extern "C" void Actor_SetHiShape(Actor *actor, int p1)
{
    actor->hiShapeShown = ((unsigned int)(p1 ^ 1) < 1);
    if (!(actor->hiShapeShown == 0)) {
        Model_ShowMesh((int)(((char *)&actor->resource)), (&s_hiShape), 0);
    }
}
