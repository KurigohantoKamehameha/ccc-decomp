#include "game/layout_funcs.h"

extern "C" int Layout_SetPartOffset(Layout *layout, int part, const Vec2 *offset)
{
    Vec3W v;
    v.x = offset->x;
    v.y = offset->y;
    v.z = 0.0f;
    return Layout_SetPartOffset3(layout, part, &v);
}
