#include "game/layout_funcs.h"
#include "game/selection_parts.h"

extern "C" {
void Layout_BindSwapX(Layout *layout, int first, int second)
{
    if (layout->mob && first >= 0 && second >= 0) {
        LayoutBind *b = Layout_FindFreeBind(layout);
        if (b) {
            b->first = first;
            b->second = second;
            b->kind = 0;
        }
    }
}
}
