#include "game/layout_funcs.h"
#include "game/layout_globals.h"

extern "C" {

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
