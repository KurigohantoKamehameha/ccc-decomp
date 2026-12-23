struct S1;
struct S1 { int f0; int f4; };
extern "C" int sceKernelClearEventFlag(int, int);
extern "C" int MovieFlags_Clear(int);
extern "C" int MovieSync_Clear(S1* p0){ int ret = 0x0; sceKernelClearEventFlag(p0->f0, 0); MovieFlags_Clear(p0->f4); return ret; }
