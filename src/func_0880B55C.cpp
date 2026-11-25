/* 0x0880B55C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xA10]; int fA10; int fA14; };
extern "C" int func_0880B250(S1*, int);
extern "C" int func_0880B55C(S1* p0, int p1, int p2){ p0->fA10 = p1; p0->fA14 = p2; if (!((p1 & 0x1) == 0)) { int r1 = func_0880B250(p0, 0x1); return r1; } int r0 = func_0880B250(p0, 0); return r0; }
