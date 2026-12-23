#include "game/layout_funcs.h"

extern "C" int func_088B71E4(Layout *l, int part, const Vec2 *offset)
{
    Vec3W v;
    v.x = offset->x;
    v.y = offset->y;
    v.z = 0.0f;
    return func_088B7278(l, part, &v);
}
