#include "game/layout_funcs.h"
#include "game/selection_parts.h"

extern "C" LayoutColor Layout_GetPartColorNamed(Layout *layout, const char *name)
{
    return Layout_GetPartColor(layout, Layout_FindPart(layout, name));
}
