#include "game/layout_funcs.h"

extern unsigned int g_PartOverrideRgb;
LayoutColor Layout_GetPartRgbOverride(Layout *l, int part)
{
    LayoutColor color = {0};
    if (!Layout_HasPartFlags(l, part, g_PartOverrideRgb))
        return color;
    LayoutPart *p = Layout_GetPartInfoConst(l, part);
    if (!p)
        return color;
    color = p->targetColor;
    return color;
}
