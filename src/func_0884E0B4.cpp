/* 0x0884E0B4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x448]; int f448; };
extern "C" void func_0884E0B4(S1* p0, int p1){ p0->f448 = (p0->f448 & (~(0x1 << p1))); }
