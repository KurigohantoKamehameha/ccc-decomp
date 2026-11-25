/* 0x08878774 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xCC]; int fCC; char padD0[0x4]; unsigned char fD4; };
extern "C" int func_08878C80(S1*, int, int);
extern "C" int func_08878774(S1* p0, int p1, int p2){ p0->fCC = p1; p0->fD4 = (p2 & 0xFF); int r0 = func_08878C80(p0, p1, (p2 & 0xFF)); return r0; }
