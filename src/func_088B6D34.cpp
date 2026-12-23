#include "game/layout_funcs.h"

extern "C" void func_088B6D34(Layout *l)
{
    if (!l->mob)
        return;
    Mob_SetTime(l->mob, -1);
}
