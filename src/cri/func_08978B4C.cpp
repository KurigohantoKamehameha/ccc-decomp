/* 0x08978B4C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S2;
struct S1 { int f0; };
struct S2 { char pad0[0x2C]; int f2C; };
extern "C" int func_08978B4C(S2* p0, int p1, S1* p2){ p2->f0 = 1; if (p0->f2C == 0) { return -1; } int r0 = ((int (*)(int, S1*))(p0->f2C))(p1, p2); return r0; }
