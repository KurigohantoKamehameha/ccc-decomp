/* 0x0890AAD8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Sets flag bits at +8. */
struct F { int a, b; unsigned int f8; };
extern "C" void func_0890AAD8(F* f, unsigned int m){ f->f8 |= m; }
