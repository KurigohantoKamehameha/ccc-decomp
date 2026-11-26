/* 0x08981110 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { int f0; };
extern "C" int func_08986F98(int);
extern "C" void func_08981110(S1* p0){ if (p0->f0 != 0) { func_08986F98(p0->f0); p0->f0 = 0; return; } return; }
