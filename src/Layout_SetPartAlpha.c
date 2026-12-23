#include "game/layout_funcs.h"

void Layout_SetPartAlpha(Layout *l, int part, LayoutColor alpha)
{
    if (l->mob) {
        LayoutColor color = Layout_GetPartColor(l, part);
        color.rgba[3] = alpha.rgba[3];
        Layout_SetPartColor(l, part, color);
    }
}
