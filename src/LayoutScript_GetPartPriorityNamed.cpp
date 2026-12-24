#include "game/layout_script_funcs.h"

int LayoutScript_GetPartPriorityNamed(Layout *script, int name, int c, int d)
{
    return LayoutScript_GetPartPriority((int)script, LayoutScript_FindPart((Script *)script, (const char *)name));
}
