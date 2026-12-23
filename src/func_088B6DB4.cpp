#define LAYOUT_BOOL
#include "game/layout_funcs.h"

extern "C" bool func_088B6DB4(Layout *l, int part, unsigned char show)
{
    LayoutPart *p = func_088B8A24(l, part);
    if (!p)
        return false;
    if (show == 1)
        func_088B9D74(l, part, p->image);
    else
        func_088B9D74(l, part, -1);
    return true;
}
