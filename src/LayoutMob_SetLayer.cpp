#include "game/mob.h"
#include "game/layout_mob_funcs.h"
#include "game/layout_script_funcs.h"

void LayoutMob_SetLayer(Mob *mob, int p1)
{
    if (mob == 0) {
        return;
    }
    LayoutScript_SetLayer((void *)(*(int *)&mob->layout), p1, (*(int *)&mob->layout));
}
