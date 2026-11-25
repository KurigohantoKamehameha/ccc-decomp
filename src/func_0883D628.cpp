/* 0x0883D628 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x390]; int f390; };
extern "C" int func_0884AAA8(int, int, int);
extern "C" void func_0883D628(S1* p0, int p1){ if (p0->f390 == 0) { return; } func_0884AAA8(p0->f390, p1, p1); return; }
