#include "game/layout_funcs.h"

extern "C" int Layout_GetFrame(Layout *l)
{
    if (!l->mob)
        return 0;
    return l->mob->time / 256;
}
