/* 0x08970FD4 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S2;
struct S1 { char pad0[0x1C]; int f1C; };
struct S2 { char pad0[0x1C]; int f1C; };
extern "C" S2* func_08974404(int);
extern "C" int func_08970FD4(S1* p0){ S2* r0 = func_08974404(p0->f1C); if (r0 == 0) { return ((0 + 0) + 0); } return (r0->f1C + 0); }
