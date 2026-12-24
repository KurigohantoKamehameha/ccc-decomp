#include "game/layout_funcs.h"
#include "game/layout_mob_funcs.h"
#include "game/mob_funcs.h"

void LayoutMob_Draw(Mob *mob, float x, float y)
{
    if (mob && mob->layout)
        Mob_Draw(mob->layout, x, y, 0);
}
