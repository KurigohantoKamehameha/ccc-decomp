#include "game/layout_funcs.h"

extern "C" void Layout_SetPartPos(Layout *layout, int part, const Vec2 *pos)
{
    Vec4 v;
    v.x = pos->x;
    v.y = pos->y;
    v.z = 0.0f;
    Layout_SetPartPos3(layout, part, &v);
}
