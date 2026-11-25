/* 0x08809AD4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S2;
struct S1 { char pad0[0x210]; float f210; float f214; float f218; };
struct S2 { float f0; float f4; float f8; };
extern "C" S2* func_08809AD4(S1* p0, S2* p1){ p1->f0 = p0->f210; p1->f4 = p0->f214; p1->f8 = p0->f218; return p1; }
