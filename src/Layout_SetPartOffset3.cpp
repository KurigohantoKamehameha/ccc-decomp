#include "game/layout_funcs.h"

extern "C" unsigned int D_08A29360;

extern "C" int Layout_SetPartOffset3(Layout *l, int part, const Vec3W *offset)
{
    LayoutPart *p = Layout_GetPartInfo(l, part);
    if (!p)
        return 0;
    *(Vec3W *)p = *offset;
    Mob_SetPartOffset(l->mob->layout, part, offset);
    Layout_SetPartFlags(l, part, D_08A29360);
    return 1;
}
