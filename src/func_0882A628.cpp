/* 0x0882A628 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x344]; int f344; char pad348[0x58]; int f3A0; int f3A4; int f3A8; };
extern "C" int func_08968438(int);
extern "C" int func_0882A628(S1* p0, int p1){ p0->f3A4 = 0; p0->f3A8 = -1; int r0 = func_08968438(p1); p0->f3A0 = r0; p0->f344 = (p0->f344 & -5); return r0; }
