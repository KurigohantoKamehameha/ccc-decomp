#include "game/layout_funcs.h"

extern "C" int LayoutMob_FindPart(Mob *mob, const char *name)
{
    if (!mob)
        return -1;
    return Mob_FindPart(mob->layout, name);
}
