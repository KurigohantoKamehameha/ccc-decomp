struct S1;
struct S1 { int f0; };
extern "C" int MovieSync_SetFlag(S1*, int);
extern "C" int sceKernelSetEventFlag(int, int);
extern "C" int MovieSync_RaiseAll(S1* p0){ int ret = 0x0; MovieSync_SetFlag(p0, 0xFF); sceKernelSetEventFlag(p0->f0, 0xFFFF); return ret; }
