/* 0x089090A0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Constructor: fills a 0x20-byte table with 0xFF. */
extern "C" void* func_0898D2BC(void*, int, unsigned int);
extern "C" void* func_089090A0(void* p){ func_0898D2BC(p, -1, 0x20); return p; }
