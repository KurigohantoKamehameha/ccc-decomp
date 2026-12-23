#include "game/layout_funcs.h"

extern "C" int func_088B7680(Layout *l, int part, unsigned int flags)
{
    LayoutPart *p = func_088B88CC(l, part);
    if (!p)
        return 0;
    return (p->flags & flags) != 0;
}
