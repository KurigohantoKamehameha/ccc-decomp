/* 0x088D9388 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S2;
struct S1;
struct S2 { char pad0[0x4]; int f4; char pad8[0xE4]; int fEC; char padF0[0x34]; int f124; char pad128[0x8C]; int f1B4; };
struct S1 { char pad0[0xC]; int fC; char pad10[0x34]; int f44; char pad48[0x8C]; int fD4; };
extern "C" S1* func_0896852C();
extern "C" int func_0893A894(void*, int, int);
extern "C" int func_088D9388(S2* p0){ S1* r0 = func_0896852C(); p0->f124 = r0->f44; p0->fEC = r0->fC; p0->f1B4 = r0->fD4; int r1 = func_0893A894(((char*)p0 + 224), p0->f4, r0->fD4); return r1; }
