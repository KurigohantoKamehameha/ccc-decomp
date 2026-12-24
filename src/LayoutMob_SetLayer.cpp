#include "game/mob.h"

extern "C" int LayoutScript_SetLayer(int, int, int);

extern "C" void LayoutMob_SetLayer(Mob *mob, int p1)
{
    if (mob == 0) {
        return;
    }
    LayoutScript_SetLayer((*(int *)&mob->layout), p1, (*(int *)&mob->layout));
}
