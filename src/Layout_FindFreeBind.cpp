#include "game/layout_funcs.h"

extern "C" LayoutBind *Layout_FindFreeBind(Layout *l)
{
    int i;
    if (!l->binds)
        return 0;
    for (i = 0; i < l->partCount; i++) {
        LayoutBind *b = &l->binds[i];
        if (b->second < 0 && b->first < 0 && b->kind == -1)
            return b;
    }
    return 0;
}
