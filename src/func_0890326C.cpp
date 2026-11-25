/* 0x0890326C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x80]; int f80; int f84; int f88; int f8C; int f90; int f94; int f98; };
extern "C" S1* func_08902EEC();
extern "C" void func_0890326C(int p0, int p1, int p2, int p3, int p4, int p5, int p6){ S1* r0 = func_08902EEC(); if (r0 == 0) { return; } r0->f80 = p2; r0->f84 = 0; r0->f88 = p3; r0->f90 = p4; r0->f94 = p5; r0->f98 = p6; r0->f8C = p4; return; }
