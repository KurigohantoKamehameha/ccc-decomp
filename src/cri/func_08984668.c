/* 0x08984668 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
int sceKernelMemset(int, int, int);
int func_08984668(int p0, int p1){ int r0 = sceKernelMemset(p0, (0 + 0), (p1 + 0)); return r0; }
