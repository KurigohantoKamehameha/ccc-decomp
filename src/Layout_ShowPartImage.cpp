#define LAYOUT_BOOL
#include "game/layout_funcs.h"

extern "C" bool Layout_ShowPartImage(Layout *l, int part, unsigned char show)
{
    LayoutPart *p = Layout_GetPartInfo(l, part);
    if (!p)
        return false;
    if (show == 1)
        Layout_SetMobPartImage(l, part, p->image);
    else
        Layout_SetMobPartImage(l, part, -1);
    return true;
}
