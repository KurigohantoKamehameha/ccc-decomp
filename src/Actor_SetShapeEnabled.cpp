#include "game/actor_funcs.h"
#include "game/area_shape_funcs.h"

extern "C" {
void Actor_SetShapeEnabled(Actor *actor, int enabled)
{
    unsigned int *p;
    if ((unsigned char)enabled) {
        actor->stateFlags &= ~ACTOR_STATE_SHAPE_DISABLED;
        p = (unsigned int *)AreaShape_FindByActor(actor);
        if (p)
            *p &= ~1;
    } else {
        actor->stateFlags |= ACTOR_STATE_SHAPE_DISABLED;
        p = (unsigned int *)AreaShape_FindByActor(actor);
        if (p)
            *p |= 1;
    }
}
}
