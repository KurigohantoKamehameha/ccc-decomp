#include "game/layout_funcs.h"
#include "game/mob_funcs.h"

extern "C" void Layout_ReadPartPos3(Layout *layout, int part, Vec4 *pos)
{
    if (!layout->mob)
        return;
    if (part < 0)
        return;
    Mob_GetPartPos(layout->mob->layout, part, pos);
}
