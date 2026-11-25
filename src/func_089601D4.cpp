/* 0x089601D4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" int func_089601D4(S1* p0){  return ((p0->f4 & 0x2) != 0); }
