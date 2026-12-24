#include "game/layout_funcs.h"

extern "C" int Layout_HasPartFlags(Layout *layout, int part, unsigned int flags)
{
    LayoutPart *p = Layout_GetPartInfoConst(layout, part);
    if (!p)
        return 0;
    return (p->flags & flags) != 0;
}
