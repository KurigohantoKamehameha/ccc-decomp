/* 0x0899ADCC — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0 -frename-registers. */
extern int D_08A2C490; extern int D_08AF4A7C[1]; int func_0899EFD0(void); int func_0899E1AC(void); int sceKernelDeleteLwMutex(void*);
int func_0899ADCC(void){ int r; if (D_08A2C490 == -1) return 0x80450001; r = func_0899EFD0(); if (r != 0) return r; r = func_0899E1AC(); if (r < 0) return r; r = sceKernelDeleteLwMutex(D_08AF4A7C); if (r < 0) return r; D_08A2C490 = -1; return 0; }
