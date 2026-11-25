/* 0x088BC1C0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; int f4; };
extern "C" int func_088BC498();
extern "C" int func_088BC2AC(int, int);
extern "C" int func_088BC1C0(S1* p0){ int r0 = func_088BC498(); if (r0 == 0) { return 0; } int r1 = func_088BC2AC(p0->f0, p0->f4); return r1; }
