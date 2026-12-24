extern "C" int g_FrameVblanks;
extern "C" int sceKernelDelayThread(unsigned int);
extern "C" int sceKernelDelayThreadCB(unsigned int);
extern "C" int sceDisplayWaitVblankStartCB(void);
extern "C" void Gfx_CountLostFrames(void);

extern "C" void Gfx_WaitVblank(int n)
{
    sceKernelDelayThread(1);
    while (g_FrameVblanks < n - 1)
        sceKernelDelayThreadCB(1);
    sceDisplayWaitVblankStartCB();
    Gfx_CountLostFrames();
}
