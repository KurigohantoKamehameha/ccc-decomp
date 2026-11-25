/* 0x08917FE8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x8]; int f8; int fC; };
extern "C" int func_08917FE8(S1* p0, int p1, int p2){ p0->f8 = p1; p0->fC = p2; return 0; }
