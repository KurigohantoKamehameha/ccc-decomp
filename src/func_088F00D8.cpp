/* 0x088F00D8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Packed header word without its top flag bit. */
extern "C" char D_7FFFFFFF[];
extern "C" unsigned int func_088F00D8(unsigned int** pp){ return **pp & (unsigned int)D_7FFFFFFF; }
