#include "game/layout_funcs.h"

extern "C" void Layout_ReadPartPos3(Layout *l, int part, Vec4 *pos)
{
    if (!l->mob)
        return;
    if (part < 0)
        return;
    Mob_GetPartPos(l->mob->layout, part, pos);
}
