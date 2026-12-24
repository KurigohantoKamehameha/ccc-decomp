#include "game/layout_funcs.h"
#include "game/layout_mob_funcs.h"

extern "C" {
LayoutColor LayoutMob_GetPartColorNamed(Mob *mob, const char *name)
{
    LayoutColor color;
    int part;
    color.word = 0;
    part = LayoutMob_FindPart(mob, name);
    if (part < 0)
        return color;
    if (mob)
        color = Mob_GetPartColor(mob->layout, part);
    return color;
}
}
