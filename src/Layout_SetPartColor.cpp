#include "game/layout_funcs.h"

extern "C" void Layout_SetPartColor(Layout *l, int part, LayoutColor color)
{
    Mob *mob = l->mob;
    if (mob)
        Mob_SetPartColor(mob->layout, part, color);
}
