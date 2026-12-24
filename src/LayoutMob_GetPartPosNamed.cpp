#include "game/vec.h"
#include "game/mob.h"

extern "C" {
int LayoutMob_FindPart(struct Mob *, int);
void Mob_GetPartPos(int, int, struct Vec4 *);

int LayoutMob_GetPartPosNamed(struct Mob *mob, int name, struct Vec4 *out)
{
    struct Vec4 v;
    int i = LayoutMob_FindPart(mob, name);
    if (i < 0)
        return 0;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    Mob_GetPartPos((int)mob->layout, i, &v);
    out->x = v.x;
    out->y = v.y;
    return 1;
}
}
