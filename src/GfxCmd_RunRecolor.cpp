#include "game/gfx_cmd.h"
#include "game/gfx_cmd_funcs.h"

extern "C" int g_RecolorColor;

int GfxCmd_RunRecolor(GfxCmd *gfxCmd)
{
    g_RecolorColor = gfxCmd->value;
    return 1;
}
