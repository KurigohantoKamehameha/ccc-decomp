extern "C" int D_08A2974C;
extern "C" int sceKernelDelayThread(unsigned int);
extern "C" int sceKernelDelayThreadCB(unsigned int);
extern "C" int sceDisplayWaitVblankStartCB(void);
extern "C" void Gfx_CountLostFrames(void);
extern "C" void Gfx_WaitVblank(int n){ sceKernelDelayThread(1); while (D_08A2974C < n - 1) sceKernelDelayThreadCB(1); sceDisplayWaitVblankStartCB(); Gfx_CountLostFrames(); }
