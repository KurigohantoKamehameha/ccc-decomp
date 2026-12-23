#include "game/layout_funcs.h"

void Layout_ApplySwapAlpha(Layout *l, LayoutBind *bind)
{
    int first = bind->first;
    int second = bind->second;
    if ((first | second) < 0)
        return;
    {
        LayoutColor a = Mob_GetPartColor(l->mob->layout, first);
        LayoutColor b = Mob_GetPartColor(l->mob->layout, second);
        unsigned char alpha = a.rgba[3];
        a.rgba[3] = b.rgba[3];
        b.rgba[3] = alpha;
        Mob_SetPartColor(l->mob->layout, first, a);
        Mob_SetPartColor(l->mob->layout, second, b);
    }
}
