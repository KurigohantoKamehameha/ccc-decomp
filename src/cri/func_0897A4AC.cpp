/* 0x0897A4AC — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { int f0[1]; };
extern "C" S1 D_08AF14AC;
extern "C" int func_0897A4AC(int p0){ if (((unsigned int)p0 < 11) == 0) { return 0; } return D_08AF14AC.f0[p0]; }
