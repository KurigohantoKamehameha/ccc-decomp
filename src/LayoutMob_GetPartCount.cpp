#include "game/layout_funcs.h"
#include "game/layout_mob_funcs.h"
#include "game/mob_funcs.h"

int LayoutMob_GetPartCount(Mob *mob)
{
    if (!mob)
        return 0;
    return Mob_GetPartCount(mob->layout);
}
