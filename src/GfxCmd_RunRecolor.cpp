#include "game/gfx_cmd.h"
#include "game/gfx_cmd_funcs.h"
#include "game/gfx_cmd_globals.h"

int GfxCmd_RunRecolor(GfxCmd *gfxCmd)
{
    (*(int *)&g_RecolorColor) = gfxCmd->value;
    return 1;
}
