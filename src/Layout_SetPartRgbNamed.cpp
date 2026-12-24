#include "game/layout_funcs.h"

void Layout_SetPartRgbNamed(Layout *layout, const char *name, LayoutColor rgb)
{
    Layout_SetPartRgb(layout, Layout_FindPart(layout, name), rgb);
}
