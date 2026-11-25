/* 0x0881B110 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x40]; int f40; char pad44[0x4D0]; float f514; };
extern "C" void func_0881B110(S1* p0, float x0){ p0->f514 = x0; p0->f40 = (p0->f40 | 0x20000000); }
