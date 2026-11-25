/* 0x0880562C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; int f4; };
extern "C" void func_0880562C(S1* p0, int p1, int p2){ if (p0->f0 != 0) { return; } p0->f0 = p1; p0->f4 = p2; return; }
