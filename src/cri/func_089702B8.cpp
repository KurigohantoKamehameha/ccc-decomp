/* 0x089702B8 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x18]; int f18; };
extern "C" S1* func_08974404();
extern "C" int func_089702B8(void){ S1* r0 = func_08974404(); if (r0 == 0) { return ((0 + 0) + 0); } return (r0->f18 + 0); }
