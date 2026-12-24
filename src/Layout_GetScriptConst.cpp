#include "game/layout_funcs.h"

extern "C" Script *Layout_GetScriptConst(Layout *layout)
{
    if (!layout->mob)
        return 0;
    return layout->mob->layout;
}
