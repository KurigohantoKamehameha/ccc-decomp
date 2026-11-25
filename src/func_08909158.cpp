/* 0x08909158 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Constructor: fills a 0x200-byte table with 0xFF. */
extern "C" void* func_0898D2BC(void*, int, unsigned int);
extern "C" void* func_08909158(void* p){ func_0898D2BC(p, -1, 0x200); return p; }
