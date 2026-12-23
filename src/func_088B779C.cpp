#include "game/layout_funcs.h"

extern "C" void func_088B779C(Layout *l, int part, const Vec2 *pos)
{
    Vec4 v;
    v.x = pos->x;
    v.y = pos->y;
    v.z = 0.0f;
    func_088B77D0(l, part, &v);
}
