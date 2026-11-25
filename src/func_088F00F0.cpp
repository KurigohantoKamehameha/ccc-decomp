/* 0x088F00F0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Top flag bit of the packed header word. */
extern "C" int func_088F00F0(unsigned int** pp){ if (**pp & 0x80000000) return 1; return 0; }
