/* 0x088BA304 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xD0]; int fD0; };
extern "C" void func_088BA304(S1* p0, int p1){ if (p0 != 0) { p0->fD0 = p1; return; } return; }
