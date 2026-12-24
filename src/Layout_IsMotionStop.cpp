#include "game/layout_funcs.h"

extern "C" int Layout_IsMotionStop(Layout *layout)
{
    if (!layout->mob)
        return 0;
    if (!(layout->mob->flags & 2))
        return 0;
    return 1;
}
