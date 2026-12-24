#include "game/layout_funcs.h"

extern "C" void Layout_BindSwapMatrix(Layout *layout, int first, int second)
{
    if (layout->mob && first >= 0 && second >= 0) {
        LayoutBind *b = Layout_FindFreeBind(layout);
        if (b) {
            b->first = first;
            b->second = second;
            b->kind = 2;
        }
    }
}
