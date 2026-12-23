#include "game/layout_funcs.h"

extern "C" void Layout_SetAllPartOffsets(Layout *l, const Vec2 *offset)
{
    int i;
    if (!l->parts)
        return;
    for (i = 0; i < l->partCount; i++)
        Layout_SetPartOffset(l, i, offset);
}
