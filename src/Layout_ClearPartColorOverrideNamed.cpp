#include "game/layout_funcs.h"
#include "game/selection_parts.h"

extern "C" void Layout_ClearPartColorOverrideNamed(Layout *layout, const char *name)
{
    Layout_ClearPartColorOverride(layout, Layout_FindPart(layout, name));
}
