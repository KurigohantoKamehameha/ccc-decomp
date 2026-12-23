struct S1;
struct S1 { int f0; };
extern "C" int sceKernelWaitEventFlag(int, int, int, int, int);
extern "C" int MovieSync_WaitAudioStart(S1* p0){ int r0 = sceKernelWaitEventFlag(p0->f0, 0x8, 0x1, 0, 0); return r0; }
