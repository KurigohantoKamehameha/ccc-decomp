#include "game/layout_funcs.h"

extern "C" int func_088B8908(Layout *l, const char *name)
{
    if (!l->mob)
        return -1;
    return Mob_FindPart(l->mob->layout, name);
}
