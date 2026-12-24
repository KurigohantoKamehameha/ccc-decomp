#include "game/layout_funcs.h"
#include "game/mob_funcs.h"

extern "C" int Layout_DeleteMob(Layout *layout)
{
    if (!layout->mob)
        return 0;
    Mob_Delete(layout->mob);
    layout->mob = 0;
    return 1;
}
