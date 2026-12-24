#include "game/layout_funcs.h"

extern "C" void Layout_SetStep(Layout *layout, int step)
{
    if (layout->mob)
        layout->mob->step = step;
}
