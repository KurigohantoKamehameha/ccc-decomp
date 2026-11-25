/* 0x088F85C0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Forwards to func_088F83BC with the first argument repeated. */
extern "C" int func_088F83BC(int, int, int, int, int, int);
extern "C" int func_088F85C0(int a, int b, int c, int d, int e){ return func_088F83BC(a, a, b, c, d, e); }
