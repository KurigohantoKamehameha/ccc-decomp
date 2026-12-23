#include "game/layout_funcs.h"

void Layout_MulPartAlpha(Layout *l, int part, LayoutColor alpha)
{
    if (l->mob) {
        LayoutColor color = Layout_GetPartColor(l, part);
        float target = alpha.rgba[3];
        float current = color.rgba[3];
        current /= 255.0f;
        target /= 255.0f;
        color.rgba[3] = (unsigned char)(int)(current * target * 255.0f);
        Layout_SetPartColor(l, part, color);
    }
}
