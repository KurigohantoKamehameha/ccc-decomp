#include "game/layout_funcs.h"

extern "C" int Layout_GetFrame(Layout *layout)
{
    if (!layout->mob)
        return 0;
    return layout->mob->time / 256;
}
