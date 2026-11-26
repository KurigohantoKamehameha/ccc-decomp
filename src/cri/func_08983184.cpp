/* 0x08983184 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { unsigned short f0; };
extern "C" int func_08983184(S1* p0, int p1){  return ((unsigned int)(((p1 ^ p0->f0) != 0) & (~(0 | p1) != 0)) < 1); }
