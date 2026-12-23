#include "game/layout_funcs.h"

extern "C" unsigned int D_08A2933C;

extern "C" void Layout_SetFlags(Layout *l, unsigned int flags)
{
    l->flags |= flags;
    if (flags & D_08A2933C)
        Mob_SetPartFlags(l->mob->layout, 0x200);
}
