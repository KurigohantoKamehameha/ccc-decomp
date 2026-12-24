#include "game/layout_funcs.h"

extern "C" {
void Layout_ApplySwapAlpha(Layout *layout, LayoutBind *bind)
{
    int first = bind->first;
    int second = bind->second;
    if ((first | second) < 0)
        return;
    {
        LayoutColor a = Mob_GetPartColor(layout->mob->layout, first);
        LayoutColor b = Mob_GetPartColor(layout->mob->layout, second);
        unsigned char alpha = a.rgba[3];
        a.rgba[3] = b.rgba[3];
        b.rgba[3] = alpha;
        Mob_SetPartColor(layout->mob->layout, first, a);
        Mob_SetPartColor(layout->mob->layout, second, b);
    }
}
}
