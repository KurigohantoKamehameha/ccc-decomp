#include "game/layout_funcs.h"

extern "C" void Layout_SetPartColor(Layout *layout, int part, LayoutColor color)
{
    Mob *mob = layout->mob;
    if (mob)
        Mob_SetPartColor(mob->layout, part, color);
}
