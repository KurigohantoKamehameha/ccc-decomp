/* 0x08911604 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Index of the lowest set bit (0 when none). */
extern "C" int func_08911604(unsigned int m){ int i; for (i = 0; i < 32; i++) { if ((m >> i) & 1) return i; } return 0; }
