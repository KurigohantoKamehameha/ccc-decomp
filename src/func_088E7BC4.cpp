/* 0x088E7BC4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Byte copy (memcpy-like, signed char). */
extern "C" void func_088E7BC4(char* d, const char* s, int n){ int i; for (i = 0; i < n; i++) { *d = *s; d++; s++; } }
