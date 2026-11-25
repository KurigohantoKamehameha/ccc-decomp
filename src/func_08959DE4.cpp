/* 0x08959DE4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x154]; int f154; };
extern "C" int func_08959DE4(S1* p0){ if (p0->f154 != 0) { return 0; } return 0x1; }
