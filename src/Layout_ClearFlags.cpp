#include "game/layout_funcs.h"
#include "game/mob_funcs.h"

extern "C" unsigned int D_08A2933C;

extern "C" void Layout_ClearFlags(Layout *layout, unsigned int flags)
{
    layout->flags &= ~flags;
    if (flags & D_08A2933C)
        Mob_ClearPartFlags(layout->mob->layout, 0x200);
}
