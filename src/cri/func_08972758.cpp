/* 0x08972758 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x8]; int f8; };
extern "C" int func_089720F8();
extern "C" int func_089726D8(int, int);
extern "C" int func_08972758(S1* p0, int p1){ int r0 = func_089720F8(); if (r0 == 0) { int r1 = func_089726D8(p0->f8, p1); return r1; } return r0; }
