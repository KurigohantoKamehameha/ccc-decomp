#include "game/layout_funcs.h"

void Layout_ApplySwapX(Layout *layout, LayoutBind *bind)
{
    short a = bind->first;
    short b = bind->second;
    if ((a | b) < 0)
        return;
    Vec2W u, v;
    u.x = 0.0f;
    u.y = 0.0f;
    Layout_GetPartPos(layout, a, (Vec2 *)&u);
    v.x = 0.0f;
    v.y = 0.0f;
    Layout_GetPartPos(layout, b, (Vec2 *)&v);
    float t = u.x;
    u.x = v.x;
    v.x = t;
    Layout_SetPartPos(layout, a, (Vec2 *)&u);
    Layout_SetPartPos(layout, b, (Vec2 *)&v);
}
