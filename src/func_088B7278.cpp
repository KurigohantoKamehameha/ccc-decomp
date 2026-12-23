#include "game/layout_funcs.h"

extern "C" unsigned int D_08A29360;

extern "C" int func_088B7278(Layout *l, int part, const Vec3W *offset)
{
    LayoutPart *p = func_088B8A24(l, part);
    if (!p)
        return 0;
    *(Vec3W *)p = *offset;
    Mob_SetPartOffset(l->mob->layout, part, offset);
    func_088B74E4(l, part, D_08A29360);
    return 1;
}
