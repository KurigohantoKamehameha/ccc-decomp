#include "game/layout_funcs.h"

extern "C" {
extern unsigned int g_PartOverrideRgb;

LayoutColor Layout_GetPartRgbOverride(Layout *layout, int part)
{
    LayoutColor color = {0};
    if (!Layout_HasPartFlags(layout, part, g_PartOverrideRgb))
        return color;
    LayoutPart *p = Layout_GetPartInfoConst(layout, part);
    if (!p)
        return color;
    color = p->targetColor;
    return color;
}
}
