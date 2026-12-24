#include "game/layout_funcs.h"
#include "game/mob_funcs.h"
#include "game/selection_parts.h"

int Layout_FindPart(Layout *layout, const char *name)
{
    if (!layout->mob)
        return -1;
    return Mob_FindPart(layout->mob->layout, name);
}
