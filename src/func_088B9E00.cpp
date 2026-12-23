#include "game/layout_funcs.h"

extern "C" int func_088B9E00(Mob *mob, const char *name)
{
    if (!mob)
        return -1;
    return Mob_FindPart(mob->layout, name);
}
