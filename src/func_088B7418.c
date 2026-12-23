#include "game/layout_funcs.h"

extern unsigned int D_08A29360;

void func_088B7418(Layout *l, int part)
{
    Vec3W v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    func_088B7278(l, part, &v);
    func_088B75CC(l, part, D_08A29360);
}
