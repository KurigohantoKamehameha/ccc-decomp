/* 0x089175E8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x28]; int f28; };
extern "C" int func_089175E8(S1* p0, int p1){ p0->f28 = p1; return 0; }
