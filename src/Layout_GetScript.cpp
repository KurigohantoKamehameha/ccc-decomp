#include "game/layout_funcs.h"

extern "C" Script *Layout_GetScript(Layout *l)
{
    if (!l->mob)
        return 0;
    return l->mob->layout;
}
