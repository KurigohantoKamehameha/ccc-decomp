/* 0x08916FB4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { int f0; int f4; int f8; int fC; };
extern "C" int func_08916FB4(S1* p0, int p1, int p2, int p3, int p4){ p0->f0 = p1; p0->f8 = p3; p0->f4 = p2; p0->fC = p4; return 0; }
