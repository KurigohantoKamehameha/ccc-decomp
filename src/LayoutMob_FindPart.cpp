#include "game/layout_funcs.h"
#include "game/layout_mob_funcs.h"
#include "game/mob_funcs.h"

int LayoutMob_FindPart(Mob *mob, const char *name)
{
    if (!mob)
        return -1;
    return Mob_FindPart(mob->layout, name);
}
