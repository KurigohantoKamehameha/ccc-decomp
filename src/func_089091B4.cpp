/* 0x089091B4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Constructor: fills a 0x400-byte table with 0xFF. */
extern "C" void* func_0898D2BC(void*, int, unsigned int);
extern "C" void* func_089091B4(void* p){ func_0898D2BC(p, -1, 0x400); return p; }
