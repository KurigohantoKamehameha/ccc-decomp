/* 0x08916B4C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xC]; int fC; int f10; int f14; };
extern "C" int func_08916B4C(S1* p0){ p0->fC = 0; p0->f10 = 0; p0->f14 = 0; return 0; }
