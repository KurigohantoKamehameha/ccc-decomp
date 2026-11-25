/* 0x089559C0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x8]; int f8; };
extern "C" int func_089559C0(S1* p0){ if (p0 == 0) { return 0; } return p0->f8; }
