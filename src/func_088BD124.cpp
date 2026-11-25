/* 0x088BD124 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x60]; int f60; };
extern "C" int func_088BD124(S1* p0){ if (p0 == 0) { return 0; } return (0 < p0->f60); }
