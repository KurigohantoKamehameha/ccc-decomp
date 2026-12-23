struct S1;
struct S1 { int f0; };
extern "C" int sceKernelWaitEventFlag(int, int, int, int, int);
extern "C" int MovieSync_WaitVideoStart(S1* p0){ int ret = 0x0; sceKernelWaitEventFlag(p0->f0, 0x4, 0x1, 0, 0); return ret; }
