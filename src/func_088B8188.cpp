#include "game/layout_funcs.h"

extern "C" int func_088B8188(Layout *l, int part)
{
    if (part < 0 || !l->mob)
        return -1;
    return Mob_GetPartPriority(l->mob->layout, part);
}
