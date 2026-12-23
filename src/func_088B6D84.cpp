#include "game/layout_funcs.h"

extern "C" void func_088B6D84(Layout *l, int step)
{
    if (l->mob)
        l->mob->step = step;
}
