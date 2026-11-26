/* 0x0899EBCC — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0 -frename-registers. */
extern int D_08AF5DF8; extern char D_08B6E6C0[1];
int __sceSasSetPitch(void*, int, int);
int sceSasSetPitch(int v, int pitch){ if (D_08AF5DF8 == 0) return 0x80420100; if (pitch == 0) return 0x80420012; return __sceSasSetPitch(D_08B6E6C0, v, pitch); }
