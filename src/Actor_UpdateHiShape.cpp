#include "game/funcs.h"
#include "game/actor.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int s_hiShape;

void Actor_UpdateHiShape(Actor *actor, int arg1)
{
    if (actor->hiShapeShown == 0) {
        Model_ShowMesh((int)(((void *)((char *)&actor->resource))), (void *)((int) &s_hiShape), (arg1 == 1) & 0xFF);
    }
}

#ifdef __cplusplus
}
#endif
