/* 0x0884C938 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x430]; int f430; };
extern "C" void func_0884C938(S1* p0){ if (p0->f430 != 0) { return; } p0->f430 = 0x1; return; }
