/* 0x08878CFC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { float f0; float f4; char pad8[0x8]; float f10; float f14; char pad18[0x8]; float f20; int f24; int f28; int f2C; int f30; };
extern "C" S1* func_08878CFC(S1* p0){ p0->f0 = 0.0f; p0->f4 = 0.0f; p0->f10 = 1.0f; p0->f14 = 1.0f; p0->f20 = 1.0f; p0->f24 = -1; p0->f28 = 0; p0->f2C = 0; p0->f30 = -1; return p0; }
