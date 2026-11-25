/* 0x0891725C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4]; int f4; char pad8[0xC]; int f14; int f18; int f1C; char pad20[0xC]; int f2C; };
extern "C" int D_08ADFD80;
extern "C" int D_08ADFD84;
extern "C" int func_089175E8(S1*, int);
extern "C" int sceKernelClearEventFlag(int, int);
extern "C" int func_0891725C(S1* p0){ D_08ADFD80 = 0; D_08ADFD84 = 0; p0->f14 = 0; p0->f18 = 0; p0->f1C = 0; p0->f2C = 0x1; func_089175E8(p0, 0x1); sceKernelClearEventFlag(p0->f4, 0); return 0; }
