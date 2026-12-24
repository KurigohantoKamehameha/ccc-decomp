#include "game/gfx_cmd.h"

extern "C" int g_RecolorColor;

extern "C" int GfxCmd_RunRecolor(GfxCmd *c)
{
    g_RecolorColor = c->value;
    return 1;
}
