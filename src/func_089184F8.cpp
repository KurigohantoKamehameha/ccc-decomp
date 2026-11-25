/* 0x089184F8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x14]; int f14; int f18; };
extern "C" int func_089184F8(S1* p0){  return (p0->f18 - p0->f14); }
