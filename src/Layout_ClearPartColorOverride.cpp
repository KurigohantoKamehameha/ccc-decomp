#include "game/layout_funcs.h"

extern "C" unsigned int g_PartOverrideColor;

extern "C" void Layout_ClearPartColorOverride(Layout *l, int part)
{
    if (!Layout_GetPartInfo(l, part))
        return;
    Layout_ClearPartFlags(l, part, g_PartOverrideColor);
}
