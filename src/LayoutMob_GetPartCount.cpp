#include "game/layout_funcs.h"

extern "C" int LayoutMob_GetPartCount(Mob *mob)
{
    if (!mob)
        return 0;
    return Mob_GetPartCount(mob->layout);
}
