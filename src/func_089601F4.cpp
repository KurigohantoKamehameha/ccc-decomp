/* 0x089601F4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" void func_089601F4(S1* p0, int p1){ if (!((p1 & 0xFF) == 0)) { p0->f4 = (p0->f4 | 0x4); return; } p0->f4 = (p0->f4 & -5); return; }
