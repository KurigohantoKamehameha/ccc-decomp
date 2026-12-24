#include "game/collision.h"
#include "game/collision_funcs.h"

void Collision_SetEnabled(Collision *o, unsigned char on)
{
    if (o) {
        if (on)
            o->flags |= 2;
        else
            o->flags &= ~2;
    }
}
