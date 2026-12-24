#include "game/layout_funcs.h"
#include "game/mob_funcs.h"

extern "C" unsigned int g_PartOffset;

extern "C" int Layout_SetPartOffset3(Layout *layout, int part, const Vec3W *offset)
{
    LayoutPart *p = Layout_GetPartInfo(layout, part);
    if (!p)
        return 0;
    *(Vec3W *)p = *offset;
    Mob_SetPartOffset(layout->mob->layout, part, offset);
    Layout_SetPartFlags(layout, part, g_PartOffset);
    return 1;
}
