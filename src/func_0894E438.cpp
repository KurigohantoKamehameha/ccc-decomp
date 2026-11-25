/* 0x0894E438 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4]; signed char f4; };
extern "C" S1 D_08B6C970;
extern "C" void func_0894E438(void){ if ((D_08B6C970.f4 & 0x1) == 0) { return; } D_08B6C970.f4 = (D_08B6C970.f4 | 0x8); return; }
