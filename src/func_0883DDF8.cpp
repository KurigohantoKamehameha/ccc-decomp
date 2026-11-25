/* 0x0883DDF8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S2;
struct S1 { S2* f0; };
struct S2 { int f0; };
extern "C" int func_088FD444(int);
extern "C" int func_0883DDF8(S1* p0){ if (p0->f0 == 0) { return 0; } if (p0->f0->f0 == 0) { return 0; } int r0 = func_088FD444(p0->f0->f0); return r0; }
