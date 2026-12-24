#include "game/layout_funcs.h"

extern "C" void *memset(void *, int, unsigned int);

extern "C" void Layout_ResetParts(Layout *layout)
{
    if (!layout->binds)
        return;
    memset(layout->binds, -1, layout->partCount * sizeof(LayoutBind));
}
