#include "game/layout_funcs.h"

extern "C" void Layout_ReturnScript(Layout *l, int id)
{
    if (!l->mob)
        return;
    if (!l->mob->layout)
        return;
    LayoutRes_ReturnCopy(id, l->mob->layout);
}
