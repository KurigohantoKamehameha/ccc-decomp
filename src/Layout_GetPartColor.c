#include "game/layout_funcs.h"

LayoutColor Layout_GetPartColor(Layout *l, int part)
{
    Mob *mob = l->mob;
    if (mob && part >= 0 && l->motion >= 0)
        return Mob_GetPartColor(mob->layout, part);
    {
        LayoutColor none;
        none.word = 0;
        return none;
    }
}
