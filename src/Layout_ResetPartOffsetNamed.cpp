#include "game/layout_funcs.h"
#include "game/selection_parts.h"

extern "C" void Layout_ResetPartOffsetNamed(Layout *layout, const char *name)
{
    Layout_ResetPartOffset(layout, Layout_FindPart(layout, name));
}
