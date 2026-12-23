#include "game/layout_funcs.h"

extern "C" void func_088BA0BC(Mob *mob, const char *name, LayoutColor color)
{
    int part = func_088B9E00(mob, name);
    if (part >= 0 && mob)
        Mob_SetPartColor(mob->layout, part, color);
}
