#include "game/layout_funcs.h"
#include "game/layout_mob_funcs.h"
#include "game/mob_funcs.h"

extern "C" {
MobPart *LayoutMob_GetPartNamed(Mob *mob, const char *name)
{
    int part;
    part = LayoutMob_GetPartCount(mob);
    if (part <= 0 || !mob->layout || (part = Mob_FindPart(mob->layout, name), part < 0)) {
        return 0;
    }
    return (MobPart *)mob->layout->tasks + part;
}
}
