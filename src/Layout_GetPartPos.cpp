#include "game/layout_funcs.h"

extern "C" {
void Layout_GetPartPos(Layout *layout, int part, Vec2 *pos)
{
    Vec4 v;
    if (!layout->mob || part < 0)
        return;
    Layout_ReadPartPos3(layout, part, &v);
    pos->x = v.x;
    pos->y = v.y;
}
}
