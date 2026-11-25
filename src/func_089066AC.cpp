/* 0x089066AC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Sets flag 0x8000 and returns 0. */
struct F { unsigned int f0; };
extern "C" int func_089066AC(F* f){ f->f0 |= 0x8000; return 0; }
