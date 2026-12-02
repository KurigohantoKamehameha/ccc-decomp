struct S1;
struct S1 { int f0; };
extern "C" int func_08916E30(S1*, int);
extern "C" int sceKernelSetEventFlag(int, int);
extern "C" int func_08916F48(S1* p0){ int ret = 0x0; func_08916E30(p0, 0xFF); sceKernelSetEventFlag(p0->f0, 0xFFFF); return ret; }
