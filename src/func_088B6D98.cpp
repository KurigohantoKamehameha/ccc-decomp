#include "game/layout_funcs.h"

extern "C" void func_088B6D98(Layout *l)
{
    if (!l->mob)
        return;
    l->mob->step = l->step;
}
