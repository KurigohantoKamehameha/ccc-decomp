#include "game/layout_mob_funcs.h"
#include "game/layout_funcs.h"

struct U {
    unsigned f;
};

bool LayoutMob_ShowPart(Mob *mob, void *part, bool on)
{
    struct U *u = (U *)LayoutMob_GetPart(mob, (int)part);
    if (!u)
        return false;
    if (on == true)
        u->f &= ~4;
    else
        u->f |= 4;
    return true;
}
