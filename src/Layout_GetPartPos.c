#include "game/layout_funcs.h"

void Layout_GetPartPos(Layout *l, int part, Vec2 *pos)
{
    Vec4 v;
    if (!l->mob || part < 0)
        return;
    Layout_ReadPartPos3(l, part, &v);
    pos->x = v.x;
    pos->y = v.y;
}
