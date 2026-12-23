#include "game/layout_funcs.h"

extern "C" Script *Layout_GetScriptConst(Layout *l)
{
    if (!l->mob)
        return 0;
    return l->mob->layout;
}
