/* 0x0899ED54 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0 -frename-registers. */
extern int D_08AF5DF8; extern char D_08B6E6C0[1];
int __sceSasGetAllEnvelopeHeights(void*, int);
int sceSasGetAllEnvelopeHeights(int a0){ if (D_08AF5DF8 == 0) return 0x80420100; return __sceSasGetAllEnvelopeHeights(D_08B6E6C0, a0); }
