#include "game/layout_funcs.h"

LayoutColor func_088BA054(Mob *mob, const char *name)
{
    LayoutColor color;
    int part;
    color.word = 0;
    part = func_088B9E00(mob, name);
    if (part < 0)
        return color;
    if (mob)
        color = Mob_GetPartColor(mob->layout, part);
    return color;
}
