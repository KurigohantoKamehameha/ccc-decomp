/* 0x089746C0 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { int f0; int f4; };
extern "C" int func_08974710();
extern "C" int func_0897AC98(int);
extern "C" void func_089746C0(S1* p0){ if (p0->f0 == 19) { int r0 = func_08974710(); if (r0 != 2) { return; } func_0897AC98(p0->f4); p0->f4 = 0; return; } return; }
