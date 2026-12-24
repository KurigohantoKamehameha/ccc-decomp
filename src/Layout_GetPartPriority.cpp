#include "game/layout_funcs.h"
#include "game/mob_funcs.h"

extern "C" int Layout_GetPartPriority(Layout *layout, int part)
{
    if (part < 0 || !layout->mob)
        return -1;
    return Mob_GetPartPriority(layout->mob->layout, part);
}
