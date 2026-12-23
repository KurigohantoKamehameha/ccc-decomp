#include "game/layout_funcs.h"

extern "C" int func_088B6C24(Layout *l)
{
    if (!l->mob)
        return 0;
    if (l->mob->flags & 2)
        return 0;
    return 1;
}
