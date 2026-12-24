#include "game/gfx_funcs.h"

extern "C" int g_RecolorMode;

void Gfx_ClearRecolorMode(void)
{
    g_RecolorMode = -1;
}
