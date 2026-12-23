#include "game/layout_funcs.h"

extern "C" int Layout_DeleteMob(Layout *l)
{
    if (!l->mob)
        return 0;
    Mob_Delete(l->mob);
    l->mob = 0;
    return 1;
}
