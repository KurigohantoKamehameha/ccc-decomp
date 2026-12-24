#include "game/layout_funcs.h"

extern "C" void Layout_SetPriority(Layout *layout, int priority)
{
    if (!layout->mob)
        return;
    Mob_SetPriority(layout->mob->layout, priority);
}
