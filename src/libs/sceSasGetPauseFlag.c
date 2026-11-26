/* 0x0899EB2C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0 -frename-registers. */
extern int D_08AF5DF8; extern char D_08B6E6C0[1];
int __sceSasGetPauseFlag(void*);
int sceSasGetPauseFlag(void){ if (D_08AF5DF8 == 0) return 0; return __sceSasGetPauseFlag(D_08B6E6C0); }
