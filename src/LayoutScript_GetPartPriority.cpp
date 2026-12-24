#include "game/layout_script_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"

int LayoutScript_GetPartPriority(int p0, int p1)
{
    if (!(p1 >= 0)) {
        return -1;
    }
    int result = Mob_GetPartPriority((Script *)p0, p1);
    return result;
}
