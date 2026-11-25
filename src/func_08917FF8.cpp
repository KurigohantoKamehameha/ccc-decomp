/* 0x08917FF8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { int f0; int f4; };
extern "C" int func_08917FF8(S1* p0, int p1){ p0->f4 = 0x1; p0->f0 = p1; return 0; }
