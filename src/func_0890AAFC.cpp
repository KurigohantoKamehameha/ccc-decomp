/* 0x0890AAFC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Tests flag bits at +8. */
struct F { int a, b; unsigned int f8; };
extern "C" int func_0890AAFC(F* f, unsigned int m){ return (f->f8 & m) != 0; }
