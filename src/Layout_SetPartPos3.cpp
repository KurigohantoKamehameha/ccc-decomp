#include "game/layout_funcs.h"

extern "C" void Layout_SetPartPos3(Layout *l, int part, const Vec4 *pos)
{
    if (!l->mob)
        return;
    Mob_SetPartPos(l->mob->layout, part, pos);
}
