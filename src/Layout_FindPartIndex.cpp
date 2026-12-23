#include "game/layout_funcs.h"

extern "C" int Layout_FindPartIndex(Layout *l, const char *name)
{
    if (!l->mob)
        return -1;
    return Mob_FindPart(l->mob->layout, name);
}
