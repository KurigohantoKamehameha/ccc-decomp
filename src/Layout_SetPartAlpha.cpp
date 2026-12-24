#include "game/layout_funcs.h"

extern "C" {
void Layout_SetPartAlpha(Layout *layout, int part, LayoutColor alpha)
{
    if (layout->mob) {
        LayoutColor color = Layout_GetPartColor(layout, part);
        color.rgba[3] = alpha.rgba[3];
        Layout_SetPartColor(layout, part, color);
    }
}
}
