#include "game/layout_funcs.h"
#include "game/selection_parts.h"

extern "C" void Layout_OverridePartColorNamed(Layout *layout, const char *name, LayoutColor target)
{
    Layout_OverridePartColor(layout, Layout_FindPart(layout, name), target);
}
