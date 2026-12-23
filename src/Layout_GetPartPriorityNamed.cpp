#include "game/layout_funcs.h"

extern "C" int Layout_GetPartPriorityNamed(Layout *l, const char *name)
{
    return Layout_GetPartPriority(l, Layout_FindPart(l, name));
}
