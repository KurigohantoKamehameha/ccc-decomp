#include "game/layout_funcs.h"

extern "C" int func_088B9DB0(Mob *mob)
{
    if (!mob)
        return 0;
    return Mob_GetPartCount(mob->layout);
}
