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
        BindPart(s, D_08A28F4C, 1, current);
        BindPart(s, D_08A28F4C, 0, next);
        BindPart(s, D_08A28F58, 1, current);
        BindPart(s, D_08A28F58, 0, next);
    } else {
        BindPart(s, D_08A28F4C, 0, next);
        BindPart(s, D_08A28F4C, 1, current);
        BindPart(s, D_08A28F58, 0, next);
        BindPart(s, D_08A28F58, 1, current);
    }
}
