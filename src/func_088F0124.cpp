/* 0x088F0124 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Word i after the header. */
extern "C" unsigned int func_088F0124(unsigned int** pp, int i){ return (*pp)[i + 1]; }
