#include "game/layout_funcs.h"

extern "C" LayoutBind *Layout_FindFreeBind(Layout *layout)
{
    int i;
    if (!layout->binds)
        return 0;
    for (i = 0; i < layout->partCount; i++) {
        LayoutBind *b = &layout->binds[i];
        if (b->second < 0 && b->first < 0 && b->kind == -1)
            return b;
    }
    return 0;
}
