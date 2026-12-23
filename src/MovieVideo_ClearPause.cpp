struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" int sceKernelClearEventFlag(int, int);
extern "C" int MovieVideo_ClearPause(S1* p0){ int r0 = sceKernelClearEventFlag(p0->f4, 0); return r0; }
