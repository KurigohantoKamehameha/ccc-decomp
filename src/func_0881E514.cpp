/* 0x0881E514 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088F072C(int, int, int, int, int);
extern "C" int func_0881E514(int p0, int p1, int p2, int p3){ int r0 = func_088F072C(p1, p0, (p3 & 0xFF), p3, p0); return r0; }
