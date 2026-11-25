/* 0x0894D180 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x6]; short f6; short f8; short fA; };
extern "C" void func_0894D180(S1* p0){ p0->f6 = -1; p0->f8 = -1; p0->fA = 0; }
