#include "game/actor.h"

extern unsigned int *AreaShape_FindByActor(Actor *);
void Actor_SetShapeEnabled(Actor *o, unsigned char off)
{
    unsigned int *p;
    if (off) {
        o->stateFlags &= ~0x40000;
        p = AreaShape_FindByActor(o);
        if (p) *p &= ~1;
    } else {
        o->stateFlags |= 0x40000;
        p = AreaShape_FindByActor(o);
        if (p) *p |= 1;
    }
}
