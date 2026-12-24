#include "game/layout_funcs.h"

extern "C" unsigned int g_PartOverrideColor;

extern "C" void Layout_ClearPartColorOverride(Layout *layout, int part)
{
    if (!Layout_GetPartInfo(layout, part))
        return;
    Layout_ClearPartFlags(layout, part, g_PartOverrideColor);
}
