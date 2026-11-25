/* 0x0883D790 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x390]; int f390[1]; };
extern "C" int func_0883D790(S1* p0, int p1){ if (p1 < 0) { return 0; } if ((p1 < 3) == 0) { return 0; } return p0->f390[p1]; }
