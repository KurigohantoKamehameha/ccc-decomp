#include "game/layout_funcs.h"

extern "C" unsigned int D_08A2933C;

extern "C" void Layout_ClearFlags(Layout *l, unsigned int flags)
{
    l->flags &= ~flags;
    if (flags & D_08A2933C)
        Mob_ClearPartFlags(l->mob->layout, 0x200);
}
