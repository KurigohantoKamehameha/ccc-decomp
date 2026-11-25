/* 0x08805588 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { int f0; int f4; int f8; };
extern "C" S1* func_08805588(S1* p0){ p0->f0 = 0; p0->f4 = 0; p0->f8 = 0; return p0; }
