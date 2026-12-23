#include "game/layout_funcs.h"

extern "C" int Layout_IsMotionStopAt(Layout *l, int motion)
{
    if (motion == l->motion)
        return Layout_IsMotionStop(l);
    return 0;
}
