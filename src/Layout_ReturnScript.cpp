#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"

extern "C" void Layout_ReturnScript(Layout *layout, int id)
{
    if (!layout->mob)
        return;
    if (!layout->mob->layout)
        return;
    LayoutRes_ReturnCopy(id, layout->mob->layout);
}
