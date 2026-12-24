#include "game/layout_funcs.h"

extern "C" int Layout_GetPartPriorityNamed(Layout *layout, const char *name)
{
    return Layout_GetPartPriority(layout, Layout_FindPart(layout, name));
}
