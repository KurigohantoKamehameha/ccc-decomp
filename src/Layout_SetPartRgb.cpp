#include "game/layout_funcs.h"

extern "C" {
void Layout_SetPartRgb(Layout *layout, int part, LayoutColor rgb)
{
    if (part >= 0) {
        LayoutColor color = Layout_GetPartColor(layout, part);
        color.rgba[0] = rgb.rgba[0];
        color.rgba[1] = rgb.rgba[1];
        color.rgba[2] = rgb.rgba[2];
        Layout_SetPartColor(layout, part, color);
    }
}
}
