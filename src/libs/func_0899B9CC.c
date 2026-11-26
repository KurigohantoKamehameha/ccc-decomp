/* 0x0899B9CC — matches Sony psp-gcc 1.3.1 (GCC 3.3.3) -O2 -G0 -frename-registers. */
extern int D_08A2C490; extern int D_08AF4A7C[1]; int sceKernelLockLwMutex(void*, int, void*); int sceKernelUnlockLwMutex(void*, int);
int func_0899E094(int, int);
int func_0899B9CC(int a, int b){ int r = 0x80450001; if (D_08A2C490 != -1) { sceKernelLockLwMutex(D_08AF4A7C, 1, 0); r = func_0899E094(a, b); sceKernelUnlockLwMutex(D_08AF4A7C, 1); } return r; }
