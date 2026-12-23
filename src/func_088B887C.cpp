#include "game/layout_funcs.h"

extern "C" void func_088B887C(Layout *l)
{
    if (!l->mob)
        return;
    Mob_NegatePriorities(l->mob->layout);
}
