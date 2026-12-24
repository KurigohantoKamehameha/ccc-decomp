#include "game/layout_funcs.h"

extern "C" void Layout_SetAllPartOffsets(Layout *layout, const Vec2 *offset)
{
    int i;
    if (!layout->parts)
        return;
    for (i = 0; i < layout->partCount; i++)
        Layout_SetPartOffset(layout, i, offset);
}
