/* 0x0883DB38 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; };
extern "C" int func_088DFB5C(int, int, int, int);
extern "C" int func_0883DB38(S1* p0, int p1){ int r0 = func_088DFB5C(p1, 0x1, 0, 0); p0->f0 = r0; return (r0 != 0); }
