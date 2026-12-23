#include "game/layout_funcs.h"

void Layout_SetPartRgb(Layout *l, int part, LayoutColor rgb)
{
    if (part >= 0) {
        LayoutColor color = Layout_GetPartColor(l, part);
        color.rgba[0] = rgb.rgba[0];
        color.rgba[1] = rgb.rgba[1];
        color.rgba[2] = rgb.rgba[2];
        Layout_SetPartColor(l, part, color);
    }
}
