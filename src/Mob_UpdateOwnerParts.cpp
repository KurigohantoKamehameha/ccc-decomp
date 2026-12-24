#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"

void Mob_UpdateOwnerParts(Mob *k)
{
    Mob_UpdateParts((MobLayout *)k->layout, 0, (Mat4 *)((int *)&k->matrix), (Mat4 *)k->color);
}
