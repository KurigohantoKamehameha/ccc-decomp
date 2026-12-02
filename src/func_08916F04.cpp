struct S1;
struct S1 { int f0; };
extern "C" int func_08916E30(S1*, int);
extern "C" int sceKernelSetEventFlag(int, int);
extern "C" int func_08916F04(S1* p0){ int ret = 0x0; func_08916E30(p0, 0x4); sceKernelSetEventFlag(p0->f0, 0x4); return ret; }
