#include "game/layout_funcs.h"

extern "C" {
LayoutColor Layout_GetPartColor(Layout *layout, int part)
{
    Mob *mob = layout->mob;
    if (mob && part >= 0 && layout->motion >= 0)
        return Mob_GetPartColor(mob->layout, part);
    {
        LayoutColor none;
        none.word = 0;
        return none;
    }
}
}
