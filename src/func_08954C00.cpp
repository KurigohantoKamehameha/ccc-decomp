/* 0x08954C00 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xDC]; int fDC; int fE0; int fE4; int fE8; int fEC; int fF0; short fF4; short fF6; };
extern "C" int func_08955E98();
extern "C" int func_08954C00(S1* p0){ if (!(p0 == 0)) { p0->fDC = 0; p0->fE0 = 0; p0->fE4 = 0; p0->fE8 = 0; p0->fEC = 0; p0->fF0 = 0; p0->fF4 = 0; p0->fF6 = 0; } int r0 = func_08955E98(); return r0; }
