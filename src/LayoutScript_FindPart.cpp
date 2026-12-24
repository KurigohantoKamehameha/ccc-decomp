#include "game/layout_funcs.h"
#include "game/layout_script_funcs.h"
#include "game/mob_funcs.h"

int LayoutScript_FindPart(Script *script, const char *name)
{
    return Mob_FindPart(script, name);
}
