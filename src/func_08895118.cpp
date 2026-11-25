/* 0x08895118 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { int f0; unsigned char f4; char pad5[0x3]; int f8; int fC; unsigned char f10; char pad11[0x3]; int f14; unsigned char f18; };
extern "C" void func_08895118(S1* p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7){ p0->f0 = p1; p0->f4 = (p2 != 0); p0->f8 = p3; p0->fC = p4; p0->f10 = (p5 != 0); p0->f14 = p6; p0->f18 = (p7 != 0); }
