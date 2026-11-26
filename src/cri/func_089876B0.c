/* 0x089876B0 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
int func_089876A8(unsigned char*);
int func_089876B0(unsigned char* p, unsigned int n){ unsigned int o = func_089876A8(p); if (n < o + 2) return 0; return (p[o] << 8) | p[o + 1]; }
