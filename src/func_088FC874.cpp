/* 0x088FC874 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x130]; int f130; };
extern "C" int func_088FC874(S1* p0, int p1){ if (p1 < 0) { return 0; } return (p0->f130 + (p1 << 6)); }
