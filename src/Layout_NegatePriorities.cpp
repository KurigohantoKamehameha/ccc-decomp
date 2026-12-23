#include "game/layout_funcs.h"

extern "C" void Layout_NegatePriorities(Layout *l)
{
    if (!l->mob)
        return;
    Mob_NegatePriorities(l->mob->layout);
}
