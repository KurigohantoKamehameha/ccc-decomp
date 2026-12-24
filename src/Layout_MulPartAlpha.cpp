#include "game/layout_funcs.h"

extern "C" {
void Layout_MulPartAlpha(Layout *layout, int part, LayoutColor alpha)
{
    if (layout->mob) {
        LayoutColor color = Layout_GetPartColor(layout, part);
        float target = alpha.rgba[3];
        float current = color.rgba[3];
        current /= 255.0f;
        target /= 255.0f;
        color.rgba[3] = (unsigned char)(int)(current * target * 255.0f);
        Layout_SetPartColor(layout, part, color);
    }
}
}
