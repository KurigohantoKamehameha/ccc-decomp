struct S1;
struct S1 { int f0; };
extern "C" int func_08916E30(S1*, int);
extern "C" int sceKernelSetEventFlag(int, int);
extern "C" int func_08916E94(S1* p0){ func_08916E30(p0, 0x8); int r1 = sceKernelSetEventFlag(p0->f0, 0x8); return r1; }
