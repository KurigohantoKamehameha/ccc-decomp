#include "game/layout_funcs.h"
#include "game/layout_globals.h"

extern "C" void Layout_ClearPartColorOverride(Layout *layout, int part)
{
    if (!Layout_GetPartInfo(layout, part))
        return;
    Layout_ClearPartFlags(layout, part, g_PartOverrideColor);
}
