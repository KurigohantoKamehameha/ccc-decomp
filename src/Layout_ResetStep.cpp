#include "game/layout_funcs.h"

extern "C" void Layout_ResetStep(Layout *layout)
{
    if (!layout->mob)
        return;
    layout->mob->step = layout->step;
}
