#include "game/layout_funcs.h"
#include "game/mob_funcs.h"

extern "C" void Layout_SetPartPriority(Layout *layout, int part, int priority)
{
    if (part < 0)
        return;
    if (!layout->mob)
        return;
    Mob_SetPartPriority(layout->mob->layout, part, priority);
}
