#include "game/layout_funcs.h"

extern "C" void Layout_SetPriority(Layout *l, int priority)
{
    if (!l->mob)
        return;
    Mob_SetPriority(l->mob->layout, priority);
}
