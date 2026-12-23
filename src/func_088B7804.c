#include "game/layout_funcs.h"

void func_088B7804(Layout *l, int first, int second)
{
    if (l->mob && first >= 0 && second >= 0) {
        LayoutBind *b = func_088B8A60(l);
        if (b) {
            b->first = first;
            b->second = second;
            b->kind = 0;
        }
    }
}
