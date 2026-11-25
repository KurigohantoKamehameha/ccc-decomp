/* 0x0893FED8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xC]; signed char fC; };
extern "C" void func_0893FED8(S1* p0){ p0->fC = (p0->fC | 0x1); }
