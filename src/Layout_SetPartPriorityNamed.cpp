#include "game/layout_funcs.h"
#include "game/selection_parts.h"

extern "C" void Layout_SetPartPriorityNamed(Layout *layout, const char *name, int priority)
{
    Layout_SetPartPriority(layout, Layout_FindPart(layout, name), priority);
}
