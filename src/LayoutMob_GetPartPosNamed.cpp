#include "game/vec.h"
#include "game/mob.h"
#include "game/layout_mob_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
int LayoutMob_GetPartPosNamed(Mob *mob, int name, Vec4 *out)
{
    struct Vec4 v;
    int i = LayoutMob_FindPart(mob, (const char *)name);
    if (i < 0)
        return 0;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    Mob_GetPartPos(mob->layout, i, &v);
    out->x = v.x;
    out->y = v.y;
    return 1;
}
}
