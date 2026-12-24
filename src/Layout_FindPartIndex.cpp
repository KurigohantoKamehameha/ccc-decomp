#include "game/layout_funcs.h"
#include "game/mob_funcs.h"

extern "C" int Layout_FindPartIndex(Layout *layout, const char *name)
{
    if (!layout->mob)
        return -1;
    return Mob_FindPart(layout->mob->layout, name);
}
