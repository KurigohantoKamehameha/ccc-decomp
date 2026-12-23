#include "game/layout_funcs.h"

extern "C" void func_088B77D0(Layout *l, int part, const Vec4 *pos)
{
    if (!l->mob)
        return;
    Mob_SetPartPos(l->mob->layout, part, pos);
}
