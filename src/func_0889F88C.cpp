/* 0x0889F88C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x8]; int f8; char padC[0x8]; int f14; };
extern "C" int func_088F03DC(int, int);
extern "C" int func_0889F88C(S1* p0){ if (!(p0->f14 >= 0)) { return ((unsigned int)p0->f8 < 1); } int r0 = func_088F03DC(p0->f14, p0->f14); return (r0 != 0); }
