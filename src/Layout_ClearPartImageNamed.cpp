#include "game/layout_funcs.h"
#include "game/selection_parts.h"

extern "C" int Layout_ClearPartImageNamed(Layout *layout, const char *name)
{
    return Layout_ClearPartImage(layout, Layout_FindPart(layout, name));
}
