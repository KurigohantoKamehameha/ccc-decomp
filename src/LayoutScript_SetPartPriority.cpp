#include "game/layout_script_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"

void LayoutScript_SetPartPriority(int p0, int p1, int p2)
{
    if (p1 < 0) {
        return;
    }
    Mob_SetPartPriority((Script *)p0, p1, p2);
}
