#include "game/layout_funcs.h"

extern "C" unsigned int g_PartOffset;

extern "C" int Layout_SetPartOffset3(Layout *l, int part, const Vec3W *offset)
{
    LayoutPart *p = Layout_GetPartInfo(l, part);
    if (!p)
        return 0;
    *(Vec3W *)p = *offset;
    Mob_SetPartOffset(l->mob->layout, part, offset);
    Layout_SetPartFlags(l, part, g_PartOffset);
    return 1;
}
