/* 0x0898751C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { int f0[1]; };
extern "C" S1 D_08A2B91C;
extern "C" int func_0898751C(int p0){ if (((unsigned int)p0 < 13) == 0) { return 0; } return D_08A2B91C.f0[p0]; }
