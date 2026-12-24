#include "game/layout_funcs.h"
#include "game/mob_funcs.h"

extern "C" void Layout_RestorePriorities(Layout *layout)
{
    if (!layout->mob)
        return;
    Mob_RestorePriorities(layout->mob->layout);
}
