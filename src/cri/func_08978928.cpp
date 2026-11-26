/* 0x08978928 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" int func_08978928(S1* p0, int p1){ if (p0->f4 == 0) { return -1; } int r0 = ((int (*)(int))(p0->f4))(p1); return r0; }
