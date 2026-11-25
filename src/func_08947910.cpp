/* 0x08947910 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S2;
struct S1 { char pad0[0x20]; float f20; float f24; float f28; float f2C; };
struct S2 { char pad0[0x20]; float f20; float f24; float f28; float f2C; };
extern "C" S2* func_08947910(S2* p0, S1* p1, float x0){ p0->f20 = (p1->f20 * x0); p0->f24 = (p1->f24 * x0); p0->f28 = (p1->f28 * x0); p0->f2C = (p1->f2C * x0); return p0; }
