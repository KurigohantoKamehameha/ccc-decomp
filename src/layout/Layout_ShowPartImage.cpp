#define LAYOUT_BOOL
#include "game/layout_funcs.h"

extern "C" bool Layout_ShowPartImage(Layout *layout, int part, unsigned char show)
{
    LayoutPart *p = Layout_GetPartInfo(layout, part);
    if (!p)
        return false;
    if (show == 1)
        Layout_SetMobPartImage(layout, part, p->image);
    else
        Layout_SetMobPartImage(layout, part, -1);
    return true;
}
