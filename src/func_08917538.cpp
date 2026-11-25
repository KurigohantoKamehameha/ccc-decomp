/* 0x08917538 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x1C]; int f1C; int f20; };
extern "C" int func_08917538(S1* p0){  return (p0->f20 - p0->f1C); }
