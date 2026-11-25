/* 0x088F8850 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Forwards to func_088F85EC with the first argument repeated. */
extern "C" int func_088F85EC(int, int, int, int, int, int, int);
extern "C" int func_088F8850(int a, int b, int c, int d, int e, int f){ return func_088F85EC(a, a, b, c, d, e, f); }
