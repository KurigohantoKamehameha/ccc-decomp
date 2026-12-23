struct S1;
struct S1 { int f0; char pad4[0x2C]; int f30; int f34; };
extern "C" int sceKernelWaitSema(int, int, int);
extern "C" int sceKernelSignalSema(int, int);
extern "C" int MovieVideo_SetWindow(S1* p0, int p1, int p2){ sceKernelWaitSema(p0->f0, 0x1, 0); p0->f30 = p1; p0->f34 = p2; sceKernelSignalSema(p0->f0, 0x1); return 0; }
