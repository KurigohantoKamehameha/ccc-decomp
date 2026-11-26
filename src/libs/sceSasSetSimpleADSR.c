/* 0x0899ECC4 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0 -frename-registers. */
extern int D_08AF5DF8; extern char D_08B6E6C0[1];
int __sceSasSetSimpleADSR(void*, int, int, int);
int sceSasSetSimpleADSR(int a0, int a1, int a2){ if (D_08AF5DF8 == 0) return 0x80420100; return __sceSasSetSimpleADSR(D_08B6E6C0, a0, a1, a2); }
