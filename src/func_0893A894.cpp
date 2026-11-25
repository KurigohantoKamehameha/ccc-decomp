/* 0x0893A894 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x8]; int f8; char padC[0xC]; int f18; char pad1C[0x28]; int f44; };
extern "C" int func_0898D2BC(void*, int, int);
extern "C" int func_0893A894(S1* p0, int p1){ p0->f8 = (p0->f44 + p1); int r0 = func_0898D2BC(((char*)p0 + 80), 0, 0x28); p0->f18 = 0; return r0; }
