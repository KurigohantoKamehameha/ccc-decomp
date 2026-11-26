/* 0x089825CC — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x8]; int f8; };
extern "C" int func_089825CC(S1* p0){ p0->f8 = -1; return -1; }
