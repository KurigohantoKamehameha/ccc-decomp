/* 0x08978954 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x8]; int f8; };
extern "C" int func_08978954(S1* p0, int p1, int p2){ if (p0->f8 == 0) { return -1; } int r0 = ((int (*)(int, int))(p0->f8))(p1, p2); return r0; }
