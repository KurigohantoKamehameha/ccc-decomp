#include "game/layout_funcs.h"

extern "C" void func_088B8848(Layout *l, int priority)
{
    if (!l->mob)
        return;
    Mob_SetPriority(l->mob->layout, priority);
}
