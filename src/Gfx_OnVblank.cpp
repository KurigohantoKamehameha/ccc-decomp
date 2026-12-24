#include "game/gfx_funcs.h"
#include "game/frame_globals.h"

extern "C" int g_VblankCount;

void Gfx_OnVblank(void)
{
    g_VblankCount++;
    g_FrameVblanks++;
}
