#include "game/layout_funcs.h"
#include "game/mem_funcs.h"

extern "C" void Layout_Delete(Layout *layout, int flags)
{
    if (!layout)
        return;
    Layout_Release(layout);
    if (flags & 1)
        Mem_Free(layout);
}
