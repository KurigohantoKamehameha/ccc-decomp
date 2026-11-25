/* 0x0890AAE8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Clears flag bits at +8. */
struct F { int a, b; unsigned int f8; };
extern "C" void func_0890AAE8(F* f, unsigned int m){ f->f8 &= ~m; }
