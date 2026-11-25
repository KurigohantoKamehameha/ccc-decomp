/* 0x08813038 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4]; int f4; int f8; };
extern "C" void func_08813038(S1* p0, int p1, int p2){ p0->f4 = p1; p0->f8 = p2; }
