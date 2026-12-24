#include "game/layout_funcs.h"
#include "game/mob_funcs.h"

extern "C" void Layout_SetPartPos3(Layout *layout, int part, const Vec4 *pos)
{
    if (!layout->mob)
        return;
    Mob_SetPartPos(layout->mob->layout, part, pos);
}
