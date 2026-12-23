#include "game/layout_funcs.h"

extern "C" void Layout_ResetStep(Layout *l)
{
    if (!l->mob)
        return;
    l->mob->step = l->step;
}
