#include "game/gfx_funcs.h"

extern "C" int g_VblankCount;
extern "C" int g_FrameVblanks;

void Gfx_OnVblank(void)
{
    g_VblankCount++;
    g_FrameVblanks++;
}
