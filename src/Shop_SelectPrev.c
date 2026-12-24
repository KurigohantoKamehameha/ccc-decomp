#include "game/selection_parts.h"

void Shop_SelectPrev(SelectScreen *s)
{
    Selection *selection = &s->selection;
    int current = selection->current;
    int candidate = current - 1;
    int next = 2;
    if (candidate >= 0) next = candidate;
    Layout_ResetParts(s->layout);
    if (current == 2) {
        BindPart(s, g_ShopBgParts, 1, current);
        BindPart(s, g_ShopBgParts, 0, next);
        BindPart(s, g_ShopMenuFontParts, 1, current);
        BindPart(s, g_ShopMenuFontParts, 0, next);
    } else {
        BindPart(s, g_ShopBgParts, 0, next);
        BindPart(s, g_ShopBgParts, 1, current);
        BindPart(s, g_ShopMenuFontParts, 0, next);
        BindPart(s, g_ShopMenuFontParts, 1, current);
    }
}
