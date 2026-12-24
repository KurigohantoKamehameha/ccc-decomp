#include "game/layout_script_funcs.h"
#include "game/layout_funcs.h"

int LayoutScript_GetPartPriorityNamed(Layout *script, int name)
{
    return LayoutScript_GetPartPriority((int)script, LayoutScript_FindPart((Script *)script, (const char *)name));
}
