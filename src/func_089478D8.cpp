/* 0x089478D8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S2;
struct S1 { char pad0[0x10]; float f10; float f14; float f18; float f1C; };
struct S2 { char pad0[0x10]; float f10; float f14; float f18; float f1C; };
extern "C" S2* func_089478D8(S2* p0, S1* p1, float x0){ p0->f10 = (p1->f10 * x0); p0->f14 = (p1->f14 * x0); p0->f18 = (p1->f18 * x0); p0->f1C = (p1->f1C * x0); return p0; }
