#include "game/layout_funcs.h"
#include "game/selection_parts.h"

extern "C" void Layout_SetPartFlagsNamed(Layout *layout, const char *name, unsigned int flags)
{
    Layout_SetPartFlags(layout, Layout_FindPart(layout, name), flags);
}
