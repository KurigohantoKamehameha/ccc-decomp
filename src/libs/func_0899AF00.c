/* 0x0899AF00 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0 -frename-registers. */
extern int D_08A2C490; extern int D_08AF4878[0x80];
int func_0899AF00(unsigned int i){ if (D_08A2C490 == -1) return 0x80450001; if (i >= 0x80) return 0x80450002; if (D_08AF4878[i] == 0) return 0x80450002; D_08AF4878[i] = 0; return 0; }
