#include "game/layout_funcs.h"

extern "C" void Layout_SetStep(Layout *l, int step)
{
    if (l->mob)
        l->mob->step = step;
}
