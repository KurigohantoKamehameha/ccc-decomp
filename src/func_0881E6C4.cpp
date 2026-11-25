/* 0x0881E6C4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" S1* func_0881E53C();
extern "C" int func_088F06EC(int);
extern "C" void func_0881E6C4(void){ S1* r0 = func_0881E53C(); if (r0 == 0) { return; } func_088F06EC(r0->f4); return; }
