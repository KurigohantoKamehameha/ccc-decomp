#include "game/layout_funcs.h"
#include "game/mob_funcs.h"

extern "C" void Layout_NegatePriorities(Layout *layout)
{
    if (!layout->mob)
        return;
    Mob_NegatePriorities(layout->mob->layout);
}
