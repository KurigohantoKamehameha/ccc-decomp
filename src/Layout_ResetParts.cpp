#include "game/layout_funcs.h"
#include "game/libc_funcs.h"

void Layout_ResetParts(Layout *layout)
{
    if (!layout->binds)
        return;
    memset(layout->binds, -1, layout->partCount * sizeof(LayoutBind));
}
