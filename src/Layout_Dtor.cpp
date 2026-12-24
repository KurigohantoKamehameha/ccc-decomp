#include "game/layout_funcs.h"

extern "C" void Mem_Free(void *);

extern "C" void Layout_Dtor(Layout *layout, int flags)
{
    if (!layout)
        return;
    Layout_Delete(layout, 2);
    if (flags & 1)
        Mem_Free(layout);
}
