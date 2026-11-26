/* 0x089788F4 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S2;
struct S1 { int f0; };
struct S2 { int f0; };
extern "C" int func_089788F4(S2* p0, int p1, S1* p2){ p2->f0 = 0; if (p0->f0 == 0) { return -1; } int r0 = ((int (*)(int, S1*))(p0->f0))(p1, p2); return r0; }
