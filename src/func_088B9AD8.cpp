#include "game/layout_funcs.h"

extern "C" int func_088B9AD8(Layout *l)
{
    if (!l->mob)
        return 0;
    Mob_Delete(l->mob);
    l->mob = 0;
    return 1;
}
