#include "game/layout_funcs.h"

extern "C" void Mem_Free(void *);
extern "C" void Layout_Dtor(Layout *l, int flags)
{
    if (!l)
        return;
    Layout_Delete(l, 2);
    if (flags & 1)
        Mem_Free(l);
}
