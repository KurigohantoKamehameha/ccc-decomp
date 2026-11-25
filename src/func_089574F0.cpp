/* 0x089574F0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x14]; int f14; };
extern "C" void func_089574F0(S1* p0){ if (p0->f14 == 0x3) { return; } if (p0->f14 == 0x4) { return; } p0->f14 = 0x3; return; }
