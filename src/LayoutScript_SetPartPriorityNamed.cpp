#include "game/layout_script_funcs.h"
#include "game/layout_funcs.h"

void LayoutScript_SetPartPriorityNamed(Layout *script, int name, int c)
{
    LayoutScript_SetPartPriority((int)script, LayoutScript_FindPart((Script *)script, (const char *)name), c);
}
