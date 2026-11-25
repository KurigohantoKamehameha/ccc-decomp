/* 0x0889CCB0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x20]; float f20; float f24; };
extern "C" void func_0889CCB0(S1* p0){ p0->f24 = p0->f20; }
