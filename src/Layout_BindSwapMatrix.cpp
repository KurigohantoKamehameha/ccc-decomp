#include "game/layout_funcs.h"

extern "C" void Layout_BindSwapMatrix(Layout *l, int first, int second)
{
    if (l->mob && first >= 0 && second >= 0) {
        LayoutBind *b = Layout_FindFreeBind(l);
        if (b) {
            b->first = first;
            b->second = second;
            b->kind = 2;
        }
    }
}
