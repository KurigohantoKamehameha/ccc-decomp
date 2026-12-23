#include "game/layout_funcs.h"

extern "C" void LayoutMob_Draw(Mob *mob, float x, float y)
{
    if (mob && mob->layout)
        Mob_Draw(mob->layout, x, y, 0);
}
