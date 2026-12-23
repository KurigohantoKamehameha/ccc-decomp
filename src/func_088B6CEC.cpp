#include "game/layout_funcs.h"

extern "C" int func_088B6CEC(Layout *l)
{
    if (!l->mob)
        return 0;
    return l->mob->time / 256;
}
