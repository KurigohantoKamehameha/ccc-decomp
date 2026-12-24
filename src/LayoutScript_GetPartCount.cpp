#include "game/layout_funcs.h"
#include "game/layout_script_funcs.h"
#include "game/mob_funcs.h"

int LayoutScript_GetPartCount(Script *script)
{
    return Mob_GetPartCount(script);
}
