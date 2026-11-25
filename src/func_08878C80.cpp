/* 0x08878C80 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xCC]; int fCC; char padD0[0x4]; unsigned char fD4; };
extern "C" int func_088B6BD0(void*, int, int, int);
extern "C" int func_088B6B50(void*, int, int, int);
extern "C" int func_08878C80(S1* p0){ if (!(p0->fD4 != 0)) { int r1 = func_088B6B50(((char*)p0 + 80), p0->fCC, 0x1, 0); return r1; } int r0 = func_088B6BD0(((char*)p0 + 80), p0->fCC, 0x1, 0); return r0; }
