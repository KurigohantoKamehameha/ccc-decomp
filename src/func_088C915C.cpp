/* 0x088C915C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xA8]; int fA8; int fAC; int fB0; };
extern "C" void func_088C915C(S1* p0, int p1){ p0->fA8 = p1; p0->fB0 = 0; p0->fAC = 0; }
