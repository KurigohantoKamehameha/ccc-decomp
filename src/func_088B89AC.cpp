#include "game/layout_funcs.h"

extern "C" Script *func_088B89AC(Layout *l)
{
    if (!l->mob)
        return 0;
    return l->mob->layout;
}
