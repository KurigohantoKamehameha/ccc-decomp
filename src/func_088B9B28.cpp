#include "game/layout_funcs.h"

extern "C" void func_088B9B28(Layout *l, int id)
{
    if (!l->mob)
        return;
    if (!l->mob->layout)
        return;
    LayoutRes_ReturnCopy(id, l->mob->layout);
}
