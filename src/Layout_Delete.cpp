#include "game/layout_funcs.h"

extern "C" void Mem_Free(void *);

extern "C" void Layout_Delete(Layout *l, int flags)
{
    if (!l)
        return;
    Layout_Release(l);
    if (flags & 1)
        Mem_Free(l);
}
