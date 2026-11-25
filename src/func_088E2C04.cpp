/* 0x088E2C04 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Waits until the vblank counter D_08A2974C reaches n-1, then for vblank start (frame pacing). */
extern "C" int D_08A2974C;
extern "C" int sceKernelDelayThread(unsigned int);
extern "C" int sceKernelDelayThreadCB(unsigned int);
extern "C" int sceDisplayWaitVblankStartCB(void);
extern "C" void func_088E2C74(void);
extern "C" void func_088E2C04(int n){ sceKernelDelayThread(1); while (D_08A2974C < n - 1) sceKernelDelayThreadCB(1); sceDisplayWaitVblankStartCB(); func_088E2C74(); }
