#include "game/selection_parts.h"

void Shop_SelectNext(SelectScreen *s)
{
    Selection *selection = &s->selection;
    int current = selection->current;
    int candidate = current + 1;
    int next = 0;
    if (candidate < 3) next = candidate;
    Layout_ResetParts(s->layout);
    if (current == 1) {
        BindPart(s, g_ShopBgParts, 1, next);
        BindPart(s, g_ShopBgParts, 0, current);
        BindPart(s, g_ShopMenuFontParts, 1, next);
        BindPart(s, g_ShopMenuFontParts, 0, current);
    } else {
        BindPart(s, g_ShopBgParts, 0, current);
        BindPart(s, g_ShopBgParts, 1, next);
        BindPart(s, g_ShopMenuFontParts, 0, current);
        BindPart(s, g_ShopMenuFontParts, 1, next);
    }
}
