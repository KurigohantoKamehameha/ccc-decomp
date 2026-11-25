/* 0x088950E8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { int f0; unsigned char f4; char pad5[0x3]; int f8; int fC; unsigned char f10; char pad11[0x3]; int f14; unsigned char f18; };
extern "C" S1* func_088950E8(S1* p0){ p0->f0 = 0x2; p0->f4 = 0x1; p0->f8 = 0xA; p0->fC = 0xA; p0->f10 = 0x1; p0->f14 = 0; p0->f18 = 0; return p0; }
