/* 0x088054F8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; };
extern "C" int func_0890C820(int, int, int, int, int, int);
extern "C" int func_088054F8(int p0, S1* p1, int p2){ if (p0 == 0) { return 0; } int r0 = func_0890C820(p0, 0, p2, -1, 0, 0); p1->f0 = r0; return (r0 != 0); }
