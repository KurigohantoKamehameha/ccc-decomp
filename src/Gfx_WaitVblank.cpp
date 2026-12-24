#include "game/gfx_funcs.h"
#include "game/frame_globals.h"

extern "C" int sceKernelDelayThread(unsigned int);
extern "C" int sceKernelDelayThreadCB(unsigned int);
extern "C" int sceDisplayWaitVblankStartCB(void);

void Gfx_WaitVblank(int n)
{
    sceKernelDelayThread(1);
    while (g_FrameVblanks < n - 1)
        sceKernelDelayThreadCB(1);
    sceDisplayWaitVblankStartCB();
    Gfx_CountLostFrames();
}
