/* 0x088F8398 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Sets field +0xC. */
struct O { int a, b, c; int fC; };
extern "C" void func_088F8398(O* o, int v){ o->fC = v; }
