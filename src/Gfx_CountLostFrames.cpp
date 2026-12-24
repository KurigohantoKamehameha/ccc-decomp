#include "game/gfx_funcs.h"
#include "game/frame_globals.h"
#include "game/gfx_globals.h"

void Gfx_CountLostFrames(void)
{
    int t = 0;
    if (g_FrameVblanks - 2)
        t = g_FrameVblanks + g_LostFrames - 2;
    g_LostFrames = t;
    g_FrameVblanks = 0;
}
