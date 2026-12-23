#include "game/layout_funcs.h"

void Layout_GetPartPos(Layout *l, int part, Vec2 *pos)
{
    Vec4 v;
    if (!l->mob || part < 0)
        return;
    func_088B76D0(l, part, &v);
    pos->x = v.x;
    pos->y = v.y;
}
