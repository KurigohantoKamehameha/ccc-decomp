/* 0x0881026C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x10]; int f10; int f14; };
extern "C" int func_0881026C(S1* p0){  return ((p0->f14 < p0->f10) ^ 0x1); }
