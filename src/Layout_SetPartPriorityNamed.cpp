#include "game/layout_funcs.h"

extern "C" void Layout_SetPartPriorityNamed(Layout *l, const char *name, int priority)
{
    Layout_SetPartPriority(l, Layout_FindPart(l, name), priority);
}
