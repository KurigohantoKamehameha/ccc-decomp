#include "game/layout_funcs.h"

extern "C" void LayoutMob_SetPartColorNamed(Mob *mob, const char *name, LayoutColor color)
{
    int part = LayoutMob_FindPart(mob, name);
    if (part >= 0 && mob)
        Mob_SetPartColor(mob->layout, part, color);
}
