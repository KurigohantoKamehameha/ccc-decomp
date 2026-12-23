#include "game/layout_funcs.h"

void func_088B8AD0(Layout *l, LayoutBind *bind)
{
    short a = bind->first;
    short b = bind->second;
    if ((a | b) < 0)
        return;
    Vec2W u, v;
    u.x = 0.0f;
    u.y = 0.0f;
    Layout_GetPartPos(l, a, (Vec2 *)&u);
    v.x = 0.0f;
    v.y = 0.0f;
    Layout_GetPartPos(l, b, (Vec2 *)&v);
    float t = u.x;
    u.x = v.x;
    v.x = t;
    func_088B779C(l, a, (Vec2 *)&u);
    func_088B779C(l, b, (Vec2 *)&v);
}
