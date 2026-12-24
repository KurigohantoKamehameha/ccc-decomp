#include "game/actor.h"

extern unsigned int *AreaShape_FindByActor(Actor *);
void Actor_SetShapeEnabled(Actor *actor, unsigned char off)
{
    unsigned int *p;
    if (off) {
        actor->stateFlags &= ~ACTOR_STATE_SHAPE_DISABLED;
        p = AreaShape_FindByActor(actor);
        if (p) *p &= ~1;
    } else {
        actor->stateFlags |= ACTOR_STATE_SHAPE_DISABLED;
        p = AreaShape_FindByActor(actor);
        if (p) *p |= 1;
    }
}
