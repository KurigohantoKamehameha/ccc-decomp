#include "game/layout_funcs.h"

extern "C" void *memset(void *, int, unsigned int);

extern "C" void Layout_ResetParts(Layout *l)
{
    if (!l->binds)
        return;
    memset(l->binds, -1, l->partCount * sizeof(LayoutBind));
}
