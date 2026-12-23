#include "game/layout_funcs.h"

extern "C" void func_088B88A4(Layout *l)
{
    if (!l->mob)
        return;
    Mob_RestorePriorities(l->mob->layout);
}
