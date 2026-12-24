#include "game/gfx_funcs.h"

extern "C" int g_FrameVblanks;
extern "C" int g_LostFrames;

void Gfx_CountLostFrames(void)
{
    int t = 0;
    if (g_FrameVblanks - 2)
        t = g_FrameVblanks + g_LostFrames - 2;
    g_LostFrames = t;
    g_FrameVblanks = 0;
}
