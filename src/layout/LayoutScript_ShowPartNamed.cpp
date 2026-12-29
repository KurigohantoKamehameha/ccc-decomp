#include "game/layout_script_funcs.h"
#include "game/sg_funcs.h"
#include "game/layout_funcs.h"

extern "C" void LayoutScript_ShowPartNamed(Layout *script, int id, bool on)
{
    LayoutScript_ShowPart(script, (void *)LayoutScript_FindPart((Script *)script, (const char *)id), on);
}
