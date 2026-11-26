/* 0x0899E95C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0 -frename-registers. */
extern int D_08AF5DF8; extern char D_08B6E6C0[1];
int __sceSasCore(void*, void*);
int sceSasCore(void* out){ if (D_08AF5DF8 == 0) return 0x80420100; if (out == 0) return 0x80420005; if ((unsigned int)out & 0x3f) return 0x80420005; return __sceSasCore(D_08B6E6C0, out); }
