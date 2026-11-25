/* 0x08826A40 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x6A]; short f6A; };
extern "C" S1* func_08826A40(S1* p0){ p0->f6A = 0; return p0; }
