/* 0x0883D430 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x38C]; int f38C; };
extern "C" int func_0883D430(S1* p0){  return ((unsigned int)(p0->f38C ^ 0x4) < 1); }
