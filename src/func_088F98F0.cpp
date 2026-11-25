/* 0x088F98F0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Writes a two-word command (8-bit op, 4-bit field and value; 8-bit op and 24-bit value) and returns the next slot. */
extern "C" unsigned int* func_088F98F0(unsigned int* p, int a, int b, int c, unsigned int d){ *p++ = (a << 24) | (((d >> 24) & 0xF) << 16) | c; *p++ = (b << 24) | (d & 0xFFFFFF); return p; }
