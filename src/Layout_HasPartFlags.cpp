#include "game/layout_funcs.h"

extern "C" int Layout_HasPartFlags(Layout *l, int part, unsigned int flags)
{
    LayoutPart *p = Layout_GetPartInfoConst(l, part);
    if (!p)
        return 0;
    return (p->flags & flags) != 0;
}
