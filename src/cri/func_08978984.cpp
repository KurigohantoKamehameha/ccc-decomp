/* 0x08978984 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S2;
struct S1 { int f0; };
struct S2 { char pad0[0xC]; int fC; };
extern "C" int func_08978984(S2* p0, int p1, int p2, int p3, S1* p4){ p4->f0 = 0; if (p0->fC == 0) { return -1; } int r0 = ((int (*)(int, int, int, S1*))(p0->fC))(p1, p2, p3, p4); return r0; }
