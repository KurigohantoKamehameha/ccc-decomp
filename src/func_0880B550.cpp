/* 0x0880B550 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xA08]; int fA08; int fA0C; };
extern "C" void func_0880B550(S1* p0, int p1, int p2){ p0->fA08 = p1; p0->fA0C = p2; }
