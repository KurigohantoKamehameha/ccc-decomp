/* 0x0888E774 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xC8]; int fC8; };
extern "C" void func_0888E774(S1* p0){ p0->fC8 = ((p0->fC8 & -9) | 0x10); }
