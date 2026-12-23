#include "game/layout_funcs.h"

extern "C" void Layout_RestorePriorities(Layout *l)
{
    if (!l->mob)
        return;
    Mob_RestorePriorities(l->mob->layout);
}
