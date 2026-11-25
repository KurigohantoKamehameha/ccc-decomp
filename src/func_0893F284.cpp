/* 0x0893F284 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xD0]; int fD0; };
extern "C" int D_08A2A378;
extern "C" S1* func_088E4790(int, int);
extern "C" int func_0893F284(void){ if (D_08A2A378 >= 0) { return D_08A2A378; } S1* r0 = func_088E4790(0x20, 0x1); return r0->fD0; }
