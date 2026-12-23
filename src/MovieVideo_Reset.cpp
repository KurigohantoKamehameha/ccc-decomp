struct S1;
struct S1 { char pad0[0x4]; int f4; char pad8[0xC]; int f14; int f18; int f1C; char pad20[0xC]; int f2C; };
extern "C" int D_08ADFD80;
extern "C" int D_08ADFD84;
extern "C" int MovieVideo_SetMode(S1*, int);
extern "C" int sceKernelClearEventFlag(int, int);
extern "C" int MovieVideo_Reset(S1* p0){ D_08ADFD80 = 0; D_08ADFD84 = 0; p0->f14 = 0; p0->f18 = 0; p0->f1C = 0; p0->f2C = 0x1; MovieVideo_SetMode(p0, 0x1); sceKernelClearEventFlag(p0->f4, 0); return 0; }
