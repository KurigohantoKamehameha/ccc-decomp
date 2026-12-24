#include "game/layout_funcs.h"

extern "C" int Layout_IsMotionStopAt(Layout *layout, int motion)
{
    if (motion == layout->motion)
        return Layout_IsMotionStop(layout);
    return 0;
}
