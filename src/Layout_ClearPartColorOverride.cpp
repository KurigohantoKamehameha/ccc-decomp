#include "game/layout_funcs.h"

extern "C" unsigned int D_08A29358;

extern "C" void Layout_ClearPartColorOverride(Layout *l, int part)
{
    if (!Layout_GetPartInfo(l, part))
        return;
    Layout_ClearPartFlags(l, part, D_08A29358);
}
