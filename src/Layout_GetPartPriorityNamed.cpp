#include "game/layout_funcs.h"
#include "game/selection_parts.h"

extern "C" int Layout_GetPartPriorityNamed(Layout *layout, const char *name)
{
    return Layout_GetPartPriority(layout, Layout_FindPart(layout, name));
}
