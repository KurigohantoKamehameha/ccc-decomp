#include "game/layout_funcs.h"

extern unsigned int D_08A29354;
LayoutColor func_088B7CF0(Layout *l, int part)
{
    LayoutColor color = {0};
    if (!func_088B7680(l, part, D_08A29354))
        return color;
    LayoutPart *p = func_088B88CC(l, part);
    if (!p)
        return color;
    color = p->targetColor;
    return color;
}
