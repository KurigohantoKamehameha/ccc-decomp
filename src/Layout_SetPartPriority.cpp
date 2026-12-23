#include "game/layout_funcs.h"

extern "C" void Layout_SetPartPriority(Layout *l, int part, int priority)
{
    if (part < 0)
        return;
    if (!l->mob)
        return;
    Mob_SetPartPriority(l->mob->layout, part, priority);
}
