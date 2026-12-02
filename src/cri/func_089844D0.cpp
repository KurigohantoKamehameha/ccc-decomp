struct S1;
struct S1 { int f0; };
extern "C" int sceKernelSetEventFlag(int, int);
extern "C" int func_089844D0(S1* p0){ int r0 = sceKernelSetEventFlag(p0->f0, 1); return r0; }
