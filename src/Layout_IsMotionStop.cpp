#include "game/layout_funcs.h"

extern "C" int Layout_IsMotionStop(Layout *l)
{
    if (!l->mob)
        return 0;
    if (!(l->mob->flags & 2))
        return 0;
    return 1;
}
