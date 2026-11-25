/* 0x089478A0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S2;
struct S1 { float f0; float f4; float f8; float fC; };
struct S2 { float f0; float f4; float f8; float fC; };
extern "C" S2* func_089478A0(S2* p0, S1* p1, float x0){ p0->f0 = (p1->f0 * x0); p0->f4 = (p1->f4 * x0); p0->f8 = (p1->f8 * x0); p0->fC = (p1->fC * x0); return p0; }
