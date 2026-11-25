/* 0x0895748C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" void func_0895748C(S1* p0){ if (p0->f4 == 0x3) { return; } if (p0->f4 == 0x4) { return; } p0->f4 = 0x3; return; }
