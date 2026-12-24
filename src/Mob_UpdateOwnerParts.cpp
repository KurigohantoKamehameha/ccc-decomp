#include "game/mob.h"

extern "C" void Mob_UpdateParts(void *, int, int *, int *);

extern "C" void Mob_UpdateOwnerParts(Mob *k)
{
    Mob_UpdateParts(k->layout, 0, ((int *)&k->matrix), k->color);
}
