#include "game/actor_funcs.h"

extern "C" {
extern unsigned int *AreaShape_FindByActor(Actor *);

void Actor_SetShapeEnabled(Actor *actor, int enabled)
{
    unsigned int *p;
    if ((unsigned char)enabled) {
        actor->stateFlags &= ~ACTOR_STATE_SHAPE_DISABLED;
        p = AreaShape_FindByActor(actor);
        if (p)
            *p &= ~1;
    } else {
        actor->stateFlags |= ACTOR_STATE_SHAPE_DISABLED;
        p = AreaShape_FindByActor(actor);
        if (p)
            *p |= 1;
    }
}
}
