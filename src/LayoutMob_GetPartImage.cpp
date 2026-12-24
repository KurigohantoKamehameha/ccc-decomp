#include "game/layout_funcs.h"
#include "game/layout_mob_funcs.h"
#include "game/mob_funcs.h"

int LayoutMob_GetPartImage(Mob *mob, int part, int *image)
{
    int found;
    if (!mob)
        return 0;
    if (!mob->layout)
        return 0;
    found = Mob_GetPartImage(mob->layout, part, 0);
    if (found < 0)
        return 0;
    *image = found;
    return 1;
}
