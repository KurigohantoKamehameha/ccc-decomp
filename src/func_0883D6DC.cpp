/* 0x0883D6DC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x390]; int f390; };
extern "C" int func_0884AB04(int);
extern "C" void func_0883D6DC(S1* p0){ if (p0->f390 == 0) { return; } func_0884AB04(p0->f390); return; }
