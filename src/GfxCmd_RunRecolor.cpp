#include "game/gfx_cmd.h"

extern "C" int g_RecolorColor;

extern "C" int GfxCmd_RunRecolor(GfxCmd *gfxCmd)
{
    g_RecolorColor = gfxCmd->value;
    return 1;
}
